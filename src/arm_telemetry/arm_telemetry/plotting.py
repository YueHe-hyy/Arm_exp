from bisect import bisect_left
import signal
import os


def initialize_plot_worker():
    signal.signal(signal.SIGINT, signal.SIG_IGN)
    if hasattr(os,"nice"):
        os.nice(10)
    import matplotlib
    matplotlib.use("Agg")


def angle_errors(state, reference):
    # Pair independently received streams using source time, not recorder callback time.
    reference=sorted(reference,key=lambda row:row[0])
    times=[row[0] for row in reference]
    errors=[]
    for measured in state:
        index=bisect_left(times,measured[0])
        candidates=reference[max(0,index-1):index+1]
        if not candidates:
            continue
        planned=min(candidates,key=lambda row:abs(row[0]-measured[0]))
        if abs(planned[0]-measured[0])<=0.01:
            errors.append((measured[0],*(measured[i]-planned[i] for i in range(1,4))))
    return errors


class ArmPlot:
    joints = ("Big", "Small", "Wrist")
    colors = ("#1268a8", "#ba5b1b", "#25784e")

    def __init__(self):
        from matplotlib.figure import Figure
        self.figure = Figure(figsize=(10, 10), constrained_layout=True)
        self.axes = self.figure.subplots(5, 1, sharex=True)
        self.figure.suptitle("Arm joint feedback and controller references")
        labels = ("Angle (deg)", "Velocity (deg/s)", "Planned acceleration (deg/s²)", "Gravity FF (N·m)")
        for axis, label in zip(self.axes, labels):
            axis.set_ylabel(label)
            axis.grid(alpha=0.25)
        self.measured = [self.make_lines(axis, "-", " measured") for axis in self.axes[:2]]
        self.planned = [
            self.make_lines(axis, "--", None if index < 2 else "")
            for index, axis in enumerate(self.axes[:3])
        ]
        self.torque = self.make_lines(self.axes[3], "-", "")
        self.axes[4].set_ylabel("Angle error (deg)")
        self.axes[4].grid(alpha=0.25)
        self.error = self.make_lines(self.axes[4], "-", "")
        for axis in self.axes:
            axis.legend(loc="upper right", ncol=3)
        self.axes[-1].set_xlabel("Time since motion started (s)")
        self.status = self.axes[0].set_title("", loc="left")

    def make_lines(self, axis, style, label_suffix):
        return [
            axis.plot([], [], linestyle=style,
                      label="_nolegend_" if label_suffix is None else joint + label_suffix,
                      color=color, linewidth=1.2)[0]
            for joint, color in zip(self.joints, self.colors)
        ]

    @staticmethod
    def update_lines(lines, rows, offset):
        times = [row[0] for row in rows]
        for index, line in enumerate(lines):
            line.set_data(times, [row[offset + index] for row in rows])

    def update(self, state, command, reference, limits):
        for index, lines in enumerate(self.measured):
            self.update_lines(lines, state, 1 + 3 * index)
        for index, lines in enumerate(self.planned):
            self.update_lines(lines, reference, 1 + 3 * index)
        self.update_lines(self.torque, command, 1)
        axis_data = [state or reference, state or reference, reference, command]
        if self.error is not None:
            error = angle_errors(state, reference)
            self.update_lines(self.error, error, 1)
            axis_data.append(error)
        for axis, has_data in zip(self.axes, axis_data):
            if has_data:
                axis.relim()
                axis.autoscale_view(scalex=False)
        self.axes[-1].set_xlim(*limits)
        missing = [name for name, rows in (
            ("feedback", state), ("reference", reference), ("torque command", command)) if not rows]
        self.status.set_text("Missing in this view: " + ", ".join(missing) if missing else "")


def save_motion_plot(path, title, state, command, reference, duration, before, after):
    plot = ArmPlot()
    plot.figure.suptitle(title)
    for axis in plot.axes:
        axis.axvline(0.0, color="#666666", linestyle=":", linewidth=1)
        axis.axvline(duration, color="#666666", linestyle=":", linewidth=1)
    plot.update(state, command, reference, (-before, duration + after))
    plot.figure.savefig(path, dpi=150)
