import os
import time

from dataclasses import dataclass
import faker
from faker import Faker
import pytest
from pexpect import *

import profile


@pytest.fixture(autouse=True)
def paths(tmpdir):
    owd = os.getcwd()
    os.chdir(tmpdir)
    yield owd, tmpdir
    os.chdir(owd)


@dataclass
class Assignment:
    name: str
    path: str
    major: int
    minor: int
    arguments: list

    def __str__(self):
        return f'assignment {self.major}.{self.minor}'


@pytest.fixture()
def assignment(request, paths):
    owd = paths[0]

    major = int(request.cls.__name__[-2])
    minor = int(request.cls.__name__[-1])
    assignment = f'assignment_{major}_{minor}'

    path = os.path.join(owd, 'solutions', assignment)
    assert os.path.isdir(path), f'Failed to find {assignment} directory'

    arguments = []

    if hasattr(request, 'param'):
        arguments.extend([str(p) for p in request.param])

    return Assignment(assignment, path, major, minor, arguments)


@pytest.fixture()
def app(assignment):
    error = profile.check(assignment)

    if error:
        pytest.exit(error)

    child = profile.spawn(assignment)

    time.sleep(0.5)
    yield App(child)
    child.terminate(force=True)


@pytest.fixture(scope='class')
def fake() -> Faker:
    return faker.Faker()


@pytest.fixture()
def code(assignment):
    code = profile.get_code(assignment)
    assert code, f'No code found for {assignment}'
    return code


def normalize_data(data):
    if data is None:
        data = []

    if type(data) in [int, float, str]:
        data = [data]

    return [str(d).strip() for d in data]


class App:
    def __init__(self, child):
        self.child = child

    def check(self, input, expected_output=None, unexpected_output=None):
        input = normalize_data(input)
        expected_output = normalize_data(expected_output)
        unexpected_output = normalize_data(unexpected_output)

        for i in input:
            self.child.sendline(i)
            time.sleep(profile.SEND_DELAY)

        assert self.child.expect([TIMEOUT, EOF]) == 1,\
            '''
            Timed out while waiting for your program to exit.
            The program might be waiting on input or have an endless loop.

            =============
            Program input
            =============

            ''' + '\n'.join(input)

        self.child.terminate(force=True)

        output = [line.strip() for line in self.child.before.split('\n')]
        missing = set(expected_output).difference(output)
        unexpected = set(unexpected_output).intersection(output)

        assert not missing and not unexpected, get_details(input, output, missing, unexpected)


def get_details(input, interaction, missing, unexpected):
    s = '\n\n'

    data_sets = [
        (input, 'Program input'),
        (interaction, 'Program interaction'),
        (missing, 'Missing output'),
        (unexpected, 'Unexpected output')
    ]

    for data, name in data_sets:
        if len(data) > 0:
            s += ''.center(50, '*') + '\n'
            s += name.center(50) + '\n'
            s += ''.center(50, '*') + '\n\n'

            s += '\n'.join(data)
            s += '\n\n'

    return s
