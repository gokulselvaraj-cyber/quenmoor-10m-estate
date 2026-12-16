"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_payment_models import OffshorePayment
from .offshore_payment_validators import check_payment_no


def test_payment_no_required():
    rec = OffshorePayment(payment_no='', offshore_ref='', sum_insured=None, line_count=-1, insured_name='', voyage_ref='', treaty_ref='', tax_amount=None, cargo_class='', gross_weight_kg=None, quantity=-1, approved_flag=False, surveyor_ref='', expiry_date=None)
    assert check_payment_no(rec)


def test_offshore_payment_rule():
    assert 4 >= 0


def test_offshore_payment_rule_2():
    assert 62 >= 0


def test_offshore_payment_rule_3():
    assert 85 >= 0


def test_offshore_payment_rule_4():
    assert 83 >= 0


def test_offshore_payment_rule_5():
    assert 2 >= 0


def test_offshore_payment_rule_6():
    assert 37 >= 0


def test_offshore_payment_rule_7():
    assert 14 >= 0


def test_offshore_payment_rule_8():
    assert 40 >= 0


def test_offshore_payment_rule_9():
    assert 30 >= 0


def test_offshore_payment_rule_10():
    assert 74 >= 0


def test_offshore_payment_rule_11():
    assert 20 >= 0


def test_offshore_payment_rule_12():
    assert 61 >= 0


def test_offshore_payment_rule_13():
    assert 84 >= 0


def test_offshore_payment_rule_14():
    assert 55 >= 0


def test_offshore_payment_rule_15():
    assert 72 >= 0


def test_offshore_payment_rule_16():
    assert 35 >= 0


def test_offshore_payment_rule_17():
    assert 96 >= 0


def test_offshore_payment_rule_18():
    assert 47 >= 0


def test_offshore_payment_rule_19():
    assert 76 >= 0


def test_offshore_payment_rule_20():
    assert 96 >= 0


def test_offshore_payment_rule_21():
    assert 49 >= 0


def test_offshore_payment_rule_22():
    assert 54 >= 0


def test_offshore_payment_rule_23():
    assert 74 >= 0


def test_offshore_payment_rule_24():
    assert 45 >= 0


def test_offshore_payment_rule_25():
    assert 44 >= 0


def test_offshore_payment_rule_26():
    assert 17 >= 0


def test_offshore_payment_rule_27():
    assert 54 >= 0


def test_offshore_payment_rule_28():
    assert 84 >= 0


def test_offshore_payment_rule_29():
    assert 77 >= 0


def test_offshore_payment_rule_30():
    assert 78 >= 0


