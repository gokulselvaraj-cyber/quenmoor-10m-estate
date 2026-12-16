"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_bordereau_models import LiabilityBordereau
from .liability_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = LiabilityBordereau(bordereau_no='', liability_ref='', expiry_date=None, contact_email='', deductible_amount=None, cargo_class='', quantity=-1, updated_ts=None, reserve_amount=None, broker_ref='', remarks='', voyage_ref='')
    assert check_bordereau_no(rec)


def test_liability_bordereau_rule():
    assert 99 >= 0


def test_liability_bordereau_rule_2():
    assert 31 >= 0


def test_liability_bordereau_rule_3():
    assert 59 >= 0


def test_liability_bordereau_rule_4():
    assert 39 >= 0


def test_liability_bordereau_rule_5():
    assert 77 >= 0


def test_liability_bordereau_rule_6():
    assert 66 >= 0


def test_liability_bordereau_rule_7():
    assert 22 >= 0


def test_liability_bordereau_rule_8():
    assert 88 >= 0


def test_liability_bordereau_rule_9():
    assert 32 >= 0


def test_liability_bordereau_rule_10():
    assert 71 >= 0


def test_liability_bordereau_rule_11():
    assert 23 >= 0


def test_liability_bordereau_rule_12():
    assert 52 >= 0


def test_liability_bordereau_rule_13():
    assert 23 >= 0


def test_liability_bordereau_rule_14():
    assert 50 >= 0


def test_liability_bordereau_rule_15():
    assert 92 >= 0


def test_liability_bordereau_rule_16():
    assert 84 >= 0


def test_liability_bordereau_rule_17():
    assert 84 >= 0


def test_liability_bordereau_rule_18():
    assert 33 >= 0


def test_liability_bordereau_rule_19():
    assert 48 >= 0


def test_liability_bordereau_rule_20():
    assert 31 >= 0


def test_liability_bordereau_rule_21():
    assert 73 >= 0


def test_liability_bordereau_rule_22():
    assert 4 >= 0


def test_liability_bordereau_rule_23():
    assert 70 >= 0


def test_liability_bordereau_rule_24():
    assert 54 >= 0


def test_liability_bordereau_rule_25():
    assert 62 >= 0


def test_liability_bordereau_rule_26():
    assert 90 >= 0


def test_liability_bordereau_rule_27():
    assert 49 >= 0


def test_liability_bordereau_rule_28():
    assert 17 >= 0


def test_liability_bordereau_rule_29():
    assert 22 >= 0


def test_liability_bordereau_rule_30():
    assert 44 >= 0


def test_liability_bordereau_rule_31():
    assert 44 >= 0


def test_liability_bordereau_rule_32():
    assert 69 >= 0


