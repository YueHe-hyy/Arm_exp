import csv
from math import ceil


def read_plot_rows(path, columns, max_points=12_000):
    """Load a bounded overview of a recorded stream, including its last sample."""
    with path.open(newline="", encoding="utf-8") as file:
        row_count = max(0, sum(1 for _ in file) - 1)
        file.seek(0)
        rows = csv.reader(file)
        header = next(rows)
        indices = [header.index(name) for name in columns]
        stride = max(1, ceil(row_count / max_points))
        sampled = [
            tuple(float(row[index]) for index in indices)
            for number, row in enumerate(rows)
            if number % stride == 0 or number == row_count - 1
        ]
    return sampled, sampled[-1][0] if sampled else 0.0


class ArmPlot:
    joints = ("Big", "Small", "Wrist")
    colors = ("#1268a8", "#ba5b1b", "#25784e")

    def __init__(self, pyplot=None, motion=False):
        if motion:
            from matplotlib.figure import Figure
            self.figure = Figure(figsize=(10, 10), constrained_layout=True)
            self.axes = self.figure.subplots(5, 1, sharex=True)
        else:
            self.figure, self.axes = pyplot.subplots(
                4, 1, sharex=True, figsize=(10, 8), constrained_layout=True)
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
        self.error = None
        if motion:
            self.axes[4].set_ylabel("Angle error (deg)")
            self.axes[4].grid(alpha=0.25)
            self.error = self.make_lines(self.axes[4], "-", "")
        for axis in self.axes:
            axis.legend(loc="upper right", ncol=3)
        self.axes[-1].set_xlabel(
            "Time since motion started (s)" if motion else "Elapsed since recording started (s)")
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
            feedback_by_stamp = {row[-1]: row for row in state}
            error = []
            for planned in reference:
                measured = feedback_by_stamp.get(planned[-1])
                if measured is not None:
                    error.append((planned[0], *(measured[i] - planned[i] for i in range(1, 4))))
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
    plot = ArmPlot(motion=True)
    plot.figure.suptitle(title)
    for axis in plot.axes:
        axis.axvline(0.0, color="#666666", linestyle=":", linewidth=1)
        axis.axvline(duration, color="#666666", linestyle=":", linewidth=1)
    plot.update(state, command, reference, (-before, duration + after))
    plot.figure.savefig(path, dpi=150)
