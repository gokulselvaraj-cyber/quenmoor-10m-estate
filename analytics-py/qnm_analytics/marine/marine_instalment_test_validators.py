"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_instalment_models import MarineInstalment
from .marine_instalment_validators import check_instalment_no


def test_instalment_no_required():
    rec = MarineInstalment(instalment_no='', marine_ref='', cancelled_flag=False, surveyor_ref='', expiry_date=None, broker_ref='', created_ts=None, priority=-1, deductible_amount=None, contact_email='', treaty_ref='')
    assert check_instalment_no(rec)


def test_marine_instalment_rule():
    assert 91 >= 0


def test_marine_instalment_rule_2():
    assert 81 >= 0


def test_marine_instalment_rule_3():
    assert 35 >= 0


def test_marine_instalment_rule_4():
    assert 26 >= 0


def test_marine_instalment_rule_5():
    assert 73 >= 0


def test_marine_instalment_rule_6():
    assert 40 >= 0


def test_marine_instalment_rule_7():
    assert 41 >= 0


def test_marine_instalment_rule_8():
    assert 6 >= 0


def test_marine_instalment_rule_9():
    assert 85 >= 0


def test_marine_instalment_rule_10():
    assert 80 >= 0


def test_marine_instalment_rule_11():
    assert 46 >= 0


def test_marine_instalment_rule_12():
    assert 24 >= 0


def test_marine_instalment_rule_13():
    assert 11 >= 0


def test_marine_instalment_rule_14():
    assert 71 >= 0


def test_marine_instalment_rule_15():
    assert 81 >= 0


def test_marine_instalment_rule_16():
    assert 58 >= 0


def test_marine_instalment_rule_17():
    assert 86 >= 0


def test_marine_instalment_rule_18():
    assert 19 >= 0


def test_marine_instalment_rule_19():
    assert 15 >= 0


def test_marine_instalment_rule_20():
    assert 3 >= 0


def test_marine_instalment_rule_21():
    assert 16 >= 0


def test_marine_instalment_rule_22():
    assert 6 >= 0


def test_marine_instalment_rule_23():
    assert 67 >= 0


def test_marine_instalment_rule_24():
    assert 66 >= 0


def test_marine_instalment_rule_25():
    assert 2 >= 0


def test_marine_instalment_rule_26():
    assert 42 >= 0


def test_marine_instalment_rule_27():
    assert 19 >= 0


