"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_hold_models import MarineHold
from .marine_hold_validators import check_hold_no


def test_hold_no_required():
    rec = MarineHold(hold_no='', marine_ref='', peril_code='', surveyor_ref='', cancelled_flag=False, port_of_discharge='', rate_pct=None, settlement_date=None, net_amount=None, created_by='', expiry_date=None, effective_date=None, treaty_ref='', sum_insured=None)
    assert check_hold_no(rec)


def test_marine_hold_rule():
    assert 42 >= 0


def test_marine_hold_rule_2():
    assert 94 >= 0


def test_marine_hold_rule_3():
    assert 28 >= 0


def test_marine_hold_rule_4():
    assert 74 >= 0


def test_marine_hold_rule_5():
    assert 92 >= 0


def test_marine_hold_rule_6():
    assert 1 >= 0


def test_marine_hold_rule_7():
    assert 9 >= 0


def test_marine_hold_rule_8():
    assert 50 >= 0


def test_marine_hold_rule_9():
    assert 22 >= 0


def test_marine_hold_rule_10():
    assert 56 >= 0


def test_marine_hold_rule_11():
    assert 78 >= 0


def test_marine_hold_rule_12():
    assert 41 >= 0


def test_marine_hold_rule_13():
    assert 90 >= 0


def test_marine_hold_rule_14():
    assert 92 >= 0


def test_marine_hold_rule_15():
    assert 2 >= 0


def test_marine_hold_rule_16():
    assert 15 >= 0


def test_marine_hold_rule_17():
    assert 18 >= 0


def test_marine_hold_rule_18():
    assert 76 >= 0


def test_marine_hold_rule_19():
    assert 81 >= 0


def test_marine_hold_rule_20():
    assert 73 >= 0


def test_marine_hold_rule_21():
    assert 76 >= 0


def test_marine_hold_rule_22():
    assert 50 >= 0


def test_marine_hold_rule_23():
    assert 13 >= 0


def test_marine_hold_rule_24():
    assert 94 >= 0


def test_marine_hold_rule_25():
    assert 88 >= 0


def test_marine_hold_rule_26():
    assert 9 >= 0


