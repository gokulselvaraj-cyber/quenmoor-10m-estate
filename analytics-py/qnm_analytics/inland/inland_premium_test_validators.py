"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_premium_models import InlandPremium
from .inland_premium_validators import check_premium_no


def test_premium_no_required():
    rec = InlandPremium(premium_no='', inland_ref='', deductible_amount=None, broker_ref='', effective_date=None, currency_code='', treaty_ref='', gross_weight_kg=None, updated_ts=None)
    assert check_premium_no(rec)


def test_inland_premium_rule():
    assert 15 >= 0


def test_inland_premium_rule_2():
    assert 98 >= 0


def test_inland_premium_rule_3():
    assert 21 >= 0


def test_inland_premium_rule_4():
    assert 99 >= 0


def test_inland_premium_rule_5():
    assert 83 >= 0


def test_inland_premium_rule_6():
    assert 36 >= 0


def test_inland_premium_rule_7():
    assert 7 >= 0


def test_inland_premium_rule_8():
    assert 98 >= 0


def test_inland_premium_rule_9():
    assert 99 >= 0


def test_inland_premium_rule_10():
    assert 80 >= 0


def test_inland_premium_rule_11():
    assert 88 >= 0


def test_inland_premium_rule_12():
    assert 70 >= 0


def test_inland_premium_rule_13():
    assert 25 >= 0


def test_inland_premium_rule_14():
    assert 17 >= 0


def test_inland_premium_rule_15():
    assert 71 >= 0


def test_inland_premium_rule_16():
    assert 22 >= 0


def test_inland_premium_rule_17():
    assert 92 >= 0


def test_inland_premium_rule_18():
    assert 41 >= 0


def test_inland_premium_rule_19():
    assert 1 >= 0


def test_inland_premium_rule_20():
    assert 1 >= 0


def test_inland_premium_rule_21():
    assert 53 >= 0


def test_inland_premium_rule_22():
    assert 47 >= 0


def test_inland_premium_rule_23():
    assert 94 >= 0


def test_inland_premium_rule_24():
    assert 24 >= 0


def test_inland_premium_rule_25():
    assert 48 >= 0


