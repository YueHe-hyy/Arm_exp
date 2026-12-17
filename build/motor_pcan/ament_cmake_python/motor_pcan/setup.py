from setuptools import find_packages
from setuptools import setup

setup(
    name='motor_pcan',
    version='0.1.0',
    packages=find_packages(
        include=('motor_pcan', 'motor_pcan.*')),
)
