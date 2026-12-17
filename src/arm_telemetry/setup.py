from setuptools import setup

package_name = "arm_telemetry"

setup(
    name=package_name,
    version="0.1.0",
    packages=[package_name],
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/" + package_name]),
        ("share/" + package_name, ["package.xml"]),
        ("share/" + package_name + "/launch", ["launch/arm_telemetry.launch.py"]),
    ],
    install_requires=["setuptools"],
    zip_safe=True,
    maintainer="Zhexuan Xu",
    maintainer_email="15779212418@qq.com",
    description="Live plots and recordings of arm feedback and commanded torque.",
    license="Apache-2.0",
    entry_points={"console_scripts": ["arm_telemetry_node = arm_telemetry.recorder:main"]},
)
