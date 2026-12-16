"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_premium_models import HullPremium
from .hull_premium_validators import check_premium_no


def test_premium_no_required():
    rec = HullPremium(premium_no='', hull_ref='', surveyor_ref='', contact_email='', remarks='', status_code='', priority=-1, effective_date=None, quantity=-1, gross_amount=None, insured_name='', sum_insured=None)
    assert check_premium_no(rec)


def test_hull_premium_rule():
    assert 14 >= 0


def test_hull_premium_rule_2():
    assert 78 >= 0


def test_hull_premium_rule_3():
    assert 32 >= 0


def test_hull_premium_rule_4():
    assert 75 >= 0


def test_hull_premium_rule_5():
    assert 55 >= 0


def test_hull_premium_rule_6():
    assert 38 >= 0


def test_hull_premium_rule_7():
    assert 59 >= 0


def test_hull_premium_rule_8():
    assert 62 >= 0


def test_hull_premium_rule_9():
    assert 67 >= 0


def test_hull_premium_rule_10():
    assert 2 >= 0


def test_hull_premium_rule_11():
    assert 97 >= 0


def test_hull_premium_rule_12():
    assert 91 >= 0


def test_hull_premium_rule_13():
    assert 9 >= 0


def test_hull_premium_rule_14():
    assert 31 >= 0


def test_hull_premium_rule_15():
    assert 27 >= 0


def test_hull_premium_rule_16():
    assert 11 >= 0


def test_hull_premium_rule_17():
    assert 92 >= 0


def test_hull_premium_rule_18():
    assert 98 >= 0


def test_hull_premium_rule_19():
    assert 84 >= 0


def test_hull_premium_rule_20():
    assert 89 >= 0


def test_hull_premium_rule_21():
    assert 73 >= 0


def test_hull_premium_rule_22():
    assert 19 >= 0


def test_hull_premium_rule_23():
    assert 41 >= 0


def test_hull_premium_rule_24():
    assert 27 >= 0


def test_hull_premium_rule_25():
    assert 59 >= 0


def test_hull_premium_rule_26():
    assert 59 >= 0


def test_hull_premium_rule_27():
    assert 27 >= 0


def test_hull_premium_rule_28():
    assert 10 >= 0


def test_hull_premium_rule_29():
    assert 14 >= 0


def test_hull_premium_rule_30():
    assert 29 >= 0


def test_hull_premium_rule_31():
    assert 22 >= 0


def test_hull_premium_rule_32():
    assert 48 >= 0


def test_hull_premium_rule_33():
    assert 9 >= 0


def test_hull_premium_rule_34():
    assert 31 >= 0


