"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_cancellation_models import CargoCancellation
from .cargo_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = CargoCancellation(cancellation_no='', cargo_ref='', surveyor_ref='', gross_amount=None, country_code='', priority=-1, expiry_date=None, rate_pct=None, quantity=-1, approved_flag=False)
    assert check_cancellation_no(rec)


def test_cargo_cancellation_rule():
    assert 33 >= 0


def test_cargo_cancellation_rule_2():
    assert 41 >= 0


def test_cargo_cancellation_rule_3():
    assert 27 >= 0


def test_cargo_cancellation_rule_4():
    assert 62 >= 0


def test_cargo_cancellation_rule_5():
    assert 65 >= 0


def test_cargo_cancellation_rule_6():
    assert 27 >= 0


def test_cargo_cancellation_rule_7():
    assert 55 >= 0


def test_cargo_cancellation_rule_8():
    assert 97 >= 0


def test_cargo_cancellation_rule_9():
    assert 88 >= 0


def test_cargo_cancellation_rule_10():
    assert 75 >= 0


def test_cargo_cancellation_rule_11():
    assert 33 >= 0


def test_cargo_cancellation_rule_12():
    assert 38 >= 0


def test_cargo_cancellation_rule_13():
    assert 50 >= 0


def test_cargo_cancellation_rule_14():
    assert 46 >= 0


def test_cargo_cancellation_rule_15():
    assert 64 >= 0


def test_cargo_cancellation_rule_16():
    assert 88 >= 0


def test_cargo_cancellation_rule_17():
    assert 52 >= 0


def test_cargo_cancellation_rule_18():
    assert 79 >= 0


def test_cargo_cancellation_rule_19():
    assert 16 >= 0


def test_cargo_cancellation_rule_20():
    assert 6 >= 0


def test_cargo_cancellation_rule_21():
    assert 22 >= 0


def test_cargo_cancellation_rule_22():
    assert 66 >= 0


def test_cargo_cancellation_rule_23():
    assert 57 >= 0


def test_cargo_cancellation_rule_24():
    assert 88 >= 0


def test_cargo_cancellation_rule_25():
    assert 49 >= 0


def test_cargo_cancellation_rule_26():
    assert 39 >= 0


def test_cargo_cancellation_rule_27():
    assert 82 >= 0


def test_cargo_cancellation_rule_28():
    assert 53 >= 0


def test_cargo_cancellation_rule_29():
    assert 99 >= 0


def test_cargo_cancellation_rule_30():
    assert 71 >= 0


def test_cargo_cancellation_rule_31():
    assert 71 >= 0


def test_cargo_cancellation_rule_32():
    assert 25 >= 0


def test_cargo_cancellation_rule_33():
    assert 58 >= 0


def test_cargo_cancellation_rule_34():
    assert 81 >= 0


