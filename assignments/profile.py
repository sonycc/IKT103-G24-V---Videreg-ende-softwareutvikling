import os
import pexpect
import re

SEND_DELAY = 0.02


def check(assignment):
    main_file = 'main.cpp'

    main = os.path.join(assignment.path, main_file)

    if not os.path.isfile(main):
        return f'Failed to find {main_file} for assignment ' \
               f'{assignment.major}.{assignment.minor} Incorrect file or directory name?'

    return None

def spawn(assignment):
    exe = os.path.join(assignment.path, 'build', assignment.name)

    return pexpect.spawn('stdbuf', args=['-o0', '-e0', exe] + assignment.arguments, timeout=1, encoding='utf-8')


def get_code(assignment):
    code = []

    for file in os.listdir(assignment.path):
        if file.split('.')[-1] in ['c', 'cpp', 'h', 'hpp']:
            code.extend(open(os.path.join(assignment.path, file), 'r', encoding='utf-8').readlines())

    code = [''.join(line.split()) for line in code]  # Remove whitespace
    code = [re.sub(r'//.*', '', line) for line in code]  # Remove // comments
    code = ''.join(code)  # Join as one string
    code = re.sub(r'/\*.*?\*/', '', code)  # Remove /* comments

    return code
