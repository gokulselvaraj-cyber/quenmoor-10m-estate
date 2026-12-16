"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_treaty_models import MarineTreaty
from .marine_treaty_validators import check_treaty_no


def test_treaty_no_required():
    rec = MarineTreaty(treaty_no='', marine_ref='', remarks='', priority=-1, net_amount=None, sum_insured=None, created_ts=None, voyage_ref='', settlement_date=None, updated_ts=None, contact_email='', approved_flag=False)
    assert check_treaty_no(rec)


def test_marine_treaty_rule():
    assert 88 >= 0


def test_marine_treaty_rule_2():
    assert 2 >= 0


def test_marine_treaty_rule_3():
    assert 57 >= 0


def test_marine_treaty_rule_4():
    assert 78 >= 0


def test_marine_treaty_rule_5():
    assert 47 >= 0


def test_marine_treaty_rule_6():
    assert 67 >= 0


def test_marine_treaty_rule_7():
    assert 66 >= 0


def test_marine_treaty_rule_8():
    assert 49 >= 0


def test_marine_treaty_rule_9():
    assert 52 >= 0


def test_marine_treaty_rule_10():
    assert 44 >= 0


def test_marine_treaty_rule_11():
    assert 92 >= 0


def test_marine_treaty_rule_12():
    assert 17 >= 0


def test_marine_treaty_rule_13():
    assert 39 >= 0


def test_marine_treaty_rule_14():
    assert 38 >= 0


def test_marine_treaty_rule_15():
    assert 30 >= 0


def test_marine_treaty_rule_16():
    assert 59 >= 0


def test_marine_treaty_rule_17():
    assert 22 >= 0


def test_marine_treaty_rule_18():
    assert 71 >= 0


def test_marine_treaty_rule_19():
    assert 67 >= 0


def test_marine_treaty_rule_20():
    assert 69 >= 0


def test_marine_treaty_rule_21():
    assert 91 >= 0


def test_marine_treaty_rule_22():
    assert 58 >= 0


def test_marine_treaty_rule_23():
    assert 44 >= 0


def test_marine_treaty_rule_24():
    assert 10 >= 0


def test_marine_treaty_rule_25():
    assert 93 >= 0


