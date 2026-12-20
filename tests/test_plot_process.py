"""Check spawn-safe plotting-module tasks without requiring Matplotlib."""
from concurrent.futures import ProcessPoolExecutor
from multiprocessing import get_context
from pathlib import Path
import os
import sys
import tempfile
import importlib.util

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"src/arm_telemetry"))
from arm_telemetry.plotting import angle_errors, save_motion_plot, initialize_plot_worker


if __name__=="__main__":
    state=[(.104,12.,22.,32.,0,0,0,(1,104000000))]
    reference=[(.100,10.,20.,30.,0,0,0,0,0,0,(1,100000000))]
    with ProcessPoolExecutor(max_workers=1,mp_context=get_context("spawn")) as pool:
        assert pool.submit(os.getpid).result(timeout=20)!=os.getpid()
        errors=pool.submit(angle_errors,state,reference).result(timeout=20)
        assert errors==[(.104,2.,2.,2.)]
        assert pool.submit(angle_errors,state,[(.4,*reference[0][1:])]).result(timeout=20)==[]
    print("Independent spawn process and nearest-source-time angle error checks passed")
    if importlib.util.find_spec("matplotlib"):
        with tempfile.TemporaryDirectory(prefix="arm-process-plot-") as folder:
            output=Path(folder)/"motion.png"
            with ProcessPoolExecutor(max_workers=1,mp_context=get_context("spawn"),
                                     initializer=initialize_plot_worker) as pool:
                pool.submit(save_motion_plot,output,"200Hz recording motion check",state,
                    [(0.,.1,.2,.3)],reference,1.,.25,1.).result(timeout=60)
            assert output.stat().st_size>1000
            assert list(Path(folder).glob("*.png"))==[output]
        print("Independent-process headless motion PNG export passed")
    else:
        print("PNG rendering skipped: Matplotlib is not installed")
