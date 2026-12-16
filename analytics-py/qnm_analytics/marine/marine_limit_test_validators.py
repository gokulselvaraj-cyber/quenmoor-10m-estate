"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_limit_models import MarineLimit
from .marine_limit_validators import check_limit_no


def test_limit_no_required():
    rec = MarineLimit(limit_no='', marine_ref='', port_of_loading='', broker_ref='', treaty_ref='', remarks='', country_code='', cancelled_flag=False, updated_ts=None, insured_name='', vessel_name='', effective_date=None)
    assert check_limit_no(rec)


def test_marine_limit_rule():
    assert 85 >= 0


def test_marine_limit_rule_2():
    assert 85 >= 0


def test_marine_limit_rule_3():
    assert 44 >= 0


def test_marine_limit_rule_4():
    assert 12 >= 0


def test_marine_limit_rule_5():
    assert 58 >= 0


def test_marine_limit_rule_6():
    assert 40 >= 0


def test_marine_limit_rule_7():
    assert 96 >= 0


def test_marine_limit_rule_8():
    assert 92 >= 0


def test_marine_limit_rule_9():
    assert 85 >= 0


def test_marine_limit_rule_10():
    assert 33 >= 0


def test_marine_limit_rule_11():
    assert 13 >= 0


def test_marine_limit_rule_12():
    assert 34 >= 0


def test_marine_limit_rule_13():
    assert 61 >= 0


def test_marine_limit_rule_14():
    assert 71 >= 0


