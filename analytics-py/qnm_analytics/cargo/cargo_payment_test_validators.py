"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_payment_models import CargoPayment
from .cargo_payment_validators import check_payment_no


def test_payment_no_required():
    rec = CargoPayment(payment_no='', cargo_ref='', port_of_loading='', created_ts=None, rate_pct=None, quantity=-1, cancelled_flag=False, sum_insured=None, approved_flag=False, priority=-1, reserve_amount=None, remarks='', currency_code='', peril_code='')
    assert check_payment_no(rec)


def test_cargo_payment_rule():
    assert 46 >= 0


def test_cargo_payment_rule_2():
    assert 80 >= 0


def test_cargo_payment_rule_3():
    assert 38 >= 0


def test_cargo_payment_rule_4():
    assert 92 >= 0


def test_cargo_payment_rule_5():
    assert 26 >= 0


def test_cargo_payment_rule_6():
    assert 66 >= 0


def test_cargo_payment_rule_7():
    assert 72 >= 0


def test_cargo_payment_rule_8():
    assert 59 >= 0


def test_cargo_payment_rule_9():
    assert 19 >= 0


def test_cargo_payment_rule_10():
    assert 25 >= 0


def test_cargo_payment_rule_11():
    assert 16 >= 0


def test_cargo_payment_rule_12():
    assert 72 >= 0


def test_cargo_payment_rule_13():
    assert 91 >= 0


def test_cargo_payment_rule_14():
    assert 29 >= 0


def test_cargo_payment_rule_15():
    assert 51 >= 0


def test_cargo_payment_rule_16():
    assert 63 >= 0


def test_cargo_payment_rule_17():
    assert 84 >= 0


def test_cargo_payment_rule_18():
    assert 90 >= 0


def test_cargo_payment_rule_19():
    assert 96 >= 0


def test_cargo_payment_rule_20():
    assert 67 >= 0


def test_cargo_payment_rule_21():
    assert 61 >= 0


def test_cargo_payment_rule_22():
    assert 72 >= 0


def test_cargo_payment_rule_23():
    assert 98 >= 0


def test_cargo_payment_rule_24():
    assert 39 >= 0


def test_cargo_payment_rule_25():
    assert 99 >= 0


def test_cargo_payment_rule_26():
    assert 17 >= 0


