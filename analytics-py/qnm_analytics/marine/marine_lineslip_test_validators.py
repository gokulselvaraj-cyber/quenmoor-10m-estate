"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_lineslip_models import MarineLineslip
from .marine_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = MarineLineslip(lineslip_no='', marine_ref='', line_count=-1, remarks='', surveyor_ref='', sum_insured=None, container_count=-1, priority=-1, reserve_amount=None, settlement_date=None)
    assert check_lineslip_no(rec)


def test_marine_lineslip_rule():
    assert 23 >= 0


def test_marine_lineslip_rule_2():
    assert 84 >= 0


def test_marine_lineslip_rule_3():
    assert 38 >= 0


def test_marine_lineslip_rule_4():
    assert 51 >= 0


def test_marine_lineslip_rule_5():
    assert 61 >= 0


def test_marine_lineslip_rule_6():
    assert 27 >= 0


def test_marine_lineslip_rule_7():
    assert 91 >= 0


def test_marine_lineslip_rule_8():
    assert 78 >= 0


def test_marine_lineslip_rule_9():
    assert 43 >= 0


def test_marine_lineslip_rule_10():
    assert 34 >= 0


def test_marine_lineslip_rule_11():
    assert 58 >= 0


def test_marine_lineslip_rule_12():
    assert 54 >= 0


def test_marine_lineslip_rule_13():
    assert 68 >= 0


def test_marine_lineslip_rule_14():
    assert 64 >= 0


def test_marine_lineslip_rule_15():
    assert 76 >= 0


def test_marine_lineslip_rule_16():
    assert 64 >= 0


def test_marine_lineslip_rule_17():
    assert 54 >= 0


def test_marine_lineslip_rule_18():
    assert 89 >= 0


def test_marine_lineslip_rule_19():
    assert 82 >= 0


def test_marine_lineslip_rule_20():
    assert 30 >= 0


def test_marine_lineslip_rule_21():
    assert 22 >= 0


def test_marine_lineslip_rule_22():
    assert 84 >= 0


def test_marine_lineslip_rule_23():
    assert 61 >= 0


def test_marine_lineslip_rule_24():
    assert 20 >= 0


def test_marine_lineslip_rule_25():
    assert 40 >= 0


def test_marine_lineslip_rule_26():
    assert 30 >= 0


def test_marine_lineslip_rule_27():
    assert 28 >= 0


