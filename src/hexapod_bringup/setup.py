from setuptools import setup
import os
from glob import glob

package_name = 'hexapod_bringup'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),

        # 🔥 INI YANG PENTING
        (os.path.join('share', package_name, 'launch'),
            glob('hexapod_bringup/launch/*.py')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='arjuna',
    maintainer_email='arjuna@email.com',
    description='Hexapod bringup',
    license='TODO',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [],
    },
)