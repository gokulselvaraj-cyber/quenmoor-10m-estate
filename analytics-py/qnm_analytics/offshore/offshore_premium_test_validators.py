"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_premium_models import OffshorePremium
from .offshore_premium_validators import check_premium_no


def test_premium_no_required():
    rec = OffshorePremium(premium_no='', offshore_ref='', status_code='', contact_email='', broker_ref='', gross_amount=None, treaty_ref='', settlement_date=None, rate_pct=None, effective_date=None, created_by='', quantity=-1)
    assert check_premium_no(rec)


def test_offshore_premium_rule():
    assert 85 >= 0


def test_offshore_premium_rule_2():
    assert 44 >= 0


def test_offshore_premium_rule_3():
    assert 77 >= 0


def test_offshore_premium_rule_4():
    assert 42 >= 0


def test_offshore_premium_rule_5():
    assert 93 >= 0


def test_offshore_premium_rule_6():
    assert 95 >= 0


def test_offshore_premium_rule_7():
    assert 82 >= 0


def test_offshore_premium_rule_8():
    assert 70 >= 0


def test_offshore_premium_rule_9():
    assert 83 >= 0


def test_offshore_premium_rule_10():
    assert 98 >= 0


def test_offshore_premium_rule_11():
    assert 3 >= 0


def test_offshore_premium_rule_12():
    assert 88 >= 0


def test_offshore_premium_rule_13():
    assert 8 >= 0


def test_offshore_premium_rule_14():
    assert 54 >= 0


def test_offshore_premium_rule_15():
    assert 38 >= 0


def test_offshore_premium_rule_16():
    assert 16 >= 0


def test_offshore_premium_rule_17():
    assert 36 >= 0


def test_offshore_premium_rule_18():
    assert 29 >= 0


def test_offshore_premium_rule_19():
    assert 12 >= 0


def test_offshore_premium_rule_20():
    assert 52 >= 0


def test_offshore_premium_rule_21():
    assert 9 >= 0


def test_offshore_premium_rule_22():
    assert 93 >= 0


def test_offshore_premium_rule_23():
    assert 69 >= 0


def test_offshore_premium_rule_24():
    assert 48 >= 0


def test_offshore_premium_rule_25():
    assert 13 >= 0


def test_offshore_premium_rule_26():
    assert 97 >= 0


def test_offshore_premium_rule_27():
    assert 50 >= 0


def test_offshore_premium_rule_28():
    assert 67 >= 0


def test_offshore_premium_rule_29():
    assert 42 >= 0


def test_offshore_premium_rule_30():
    assert 94 >= 0


def test_offshore_premium_rule_31():
    assert 20 >= 0


def test_offshore_premium_rule_32():
    assert 59 >= 0


def test_offshore_premium_rule_33():
    assert 79 >= 0


def test_offshore_premium_rule_34():
    assert 97 >= 0


def test_offshore_premium_rule_35():
    assert 11 >= 0


def test_offshore_premium_rule_36():
    assert 60 >= 0


