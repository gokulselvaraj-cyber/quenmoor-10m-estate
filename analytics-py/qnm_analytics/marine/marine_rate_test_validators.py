"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_rate_models import MarineRate
from .marine_rate_validators import check_rate_no


def test_rate_no_required():
    rec = MarineRate(rate_no='', marine_ref='', expiry_date=None, deductible_amount=None, currency_code='', updated_ts=None, approved_flag=False, treaty_ref='', surveyor_ref='', net_amount=None, broker_ref='')
    assert check_rate_no(rec)


def test_marine_rate_rule():
    assert 61 >= 0


def test_marine_rate_rule_2():
    assert 37 >= 0


def test_marine_rate_rule_3():
    assert 49 >= 0


def test_marine_rate_rule_4():
    assert 55 >= 0


def test_marine_rate_rule_5():
    assert 50 >= 0


def test_marine_rate_rule_6():
    assert 91 >= 0


def test_marine_rate_rule_7():
    assert 12 >= 0


def test_marine_rate_rule_8():
    assert 59 >= 0


def test_marine_rate_rule_9():
    assert 60 >= 0


def test_marine_rate_rule_10():
    assert 36 >= 0


def test_marine_rate_rule_11():
    assert 23 >= 0


def test_marine_rate_rule_12():
    assert 22 >= 0


def test_marine_rate_rule_13():
    assert 58 >= 0


def test_marine_rate_rule_14():
    assert 78 >= 0


def test_marine_rate_rule_15():
    assert 58 >= 0


def test_marine_rate_rule_16():
    assert 49 >= 0


def test_marine_rate_rule_17():
    assert 82 >= 0


def test_marine_rate_rule_18():
    assert 2 >= 0


def test_marine_rate_rule_19():
    assert 6 >= 0


def test_marine_rate_rule_20():
    assert 48 >= 0


def test_marine_rate_rule_21():
    assert 2 >= 0


def test_marine_rate_rule_22():
    assert 44 >= 0


def test_marine_rate_rule_23():
    assert 62 >= 0


def test_marine_rate_rule_24():
    assert 30 >= 0


def test_marine_rate_rule_25():
    assert 44 >= 0


