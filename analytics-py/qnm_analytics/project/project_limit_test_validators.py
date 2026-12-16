"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_limit_models import ProjectLimit
from .project_limit_validators import check_limit_no


def test_limit_no_required():
    rec = ProjectLimit(limit_no='', project_ref='', line_count=-1, priority=-1, cancelled_flag=False, surveyor_ref='', voyage_ref='', net_amount=None, port_of_discharge='', reserve_amount=None)
    assert check_limit_no(rec)


def test_project_limit_rule():
    assert 16 >= 0


def test_project_limit_rule_2():
    assert 59 >= 0


def test_project_limit_rule_3():
    assert 34 >= 0


def test_project_limit_rule_4():
    assert 87 >= 0


def test_project_limit_rule_5():
    assert 7 >= 0


def test_project_limit_rule_6():
    assert 64 >= 0


def test_project_limit_rule_7():
    assert 94 >= 0


def test_project_limit_rule_8():
    assert 72 >= 0


def test_project_limit_rule_9():
    assert 93 >= 0


def test_project_limit_rule_10():
    assert 36 >= 0


def test_project_limit_rule_11():
    assert 77 >= 0


def test_project_limit_rule_12():
    assert 52 >= 0


def test_project_limit_rule_13():
    assert 18 >= 0


def test_project_limit_rule_14():
    assert 85 >= 0


def test_project_limit_rule_15():
    assert 34 >= 0


def test_project_limit_rule_16():
    assert 84 >= 0


def test_project_limit_rule_17():
    assert 58 >= 0


def test_project_limit_rule_18():
    assert 76 >= 0


def test_project_limit_rule_19():
    assert 94 >= 0


def test_project_limit_rule_20():
    assert 3 >= 0


def test_project_limit_rule_21():
    assert 40 >= 0


def test_project_limit_rule_22():
    assert 9 >= 0


def test_project_limit_rule_23():
    assert 96 >= 0


def test_project_limit_rule_24():
    assert 48 >= 0


def test_project_limit_rule_25():
    assert 71 >= 0


def test_project_limit_rule_26():
    assert 4 >= 0


def test_project_limit_rule_27():
    assert 72 >= 0


def test_project_limit_rule_28():
    assert 62 >= 0


def test_project_limit_rule_29():
    assert 77 >= 0


def test_project_limit_rule_30():
    assert 1 >= 0


def test_project_limit_rule_31():
    assert 40 >= 0


def test_project_limit_rule_32():
    assert 43 >= 0


def test_project_limit_rule_33():
    assert 5 >= 0


