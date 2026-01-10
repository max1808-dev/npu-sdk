#!/usr/bin/env python3

import os
import sys
import time
import subprocess

VALID_MAKEFILE_NAMES = ['Makefile', 'makefile', "GNUMakefile"]

test_dir = [
"./mnist/src/",
"./efficientnet/src/",
"./resnet50v2/src",
"./yoloface-50k/src",
"./face_recognition",
"./gesture-detection",
"./yolov5_digital_recognition",
"./yolov5_lprnet",
"./yolov8n/src",
"./mobilenetv2/src",
"./efficientnetv2/src",
"./fdmobilenet/src",
"./mobilenetv1/src",
"./resnetv1/src",
"./st_yolo_lc_v1/src",
"./st_yolo_x/src",
"./tiny_yolo_v2/src",
"./lprnet/src"
]
# get all the files of the path
def get_Listfiles(path):
    Filelist = []
    for home, dirs, files in os.walk(path):
        for file in files:
            if file in VALID_MAKEFILE_NAMES:
                # include path
                Filelist.append(os.path.join(home, file))
                #Filelist.append(file)
    #print (Filelist)

    return Filelist

if __name__ == '__main__':
    pw = os.path.abspath(".")
    # mkfilelist = get_Listfiles(pw)
    mkfilelist = []
    for dir in test_dir:
        mkfilelist.append(pw + '/' + dir)
    print('makefile %d' % len(mkfilelist))
    for mk in mkfilelist:
        print(mk)
        #mkdir = os.path.dirname(mk)
        mkdir = mk
        cmd = 'cd' + ' ' + mk
        print(cmd)
        os.chdir(mkdir)
        os.system('bash /Local/shuzhuo/tinyML/nacc/nuclei-aisdk_v1.0.3/Components/tflm/examples/test.sh')

