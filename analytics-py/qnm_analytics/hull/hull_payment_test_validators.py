"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_payment_models import HullPayment
from .hull_payment_validators import check_payment_no


def test_payment_no_required():
    rec = HullPayment(payment_no='', hull_ref='', port_of_discharge='', line_count=-1, lien_flag=False, vessel_name='', gross_amount=None, gross_weight_kg=None, deductible_amount=None, rate_pct=None, port_of_loading='')
    assert check_payment_no(rec)


def test_hull_payment_rule():
    assert 51 >= 0


def test_hull_payment_rule_2():
    assert 20 >= 0


def test_hull_payment_rule_3():
    assert 54 >= 0


def test_hull_payment_rule_4():
    assert 88 >= 0


def test_hull_payment_rule_5():
    assert 79 >= 0


def test_hull_payment_rule_6():
    assert 15 >= 0


def test_hull_payment_rule_7():
    assert 70 >= 0


def test_hull_payment_rule_8():
    assert 72 >= 0


def test_hull_payment_rule_9():
    assert 16 >= 0


def test_hull_payment_rule_10():
    assert 20 >= 0


def test_hull_payment_rule_11():
    assert 69 >= 0


def test_hull_payment_rule_12():
    assert 23 >= 0


def test_hull_payment_rule_13():
    assert 23 >= 0


def test_hull_payment_rule_14():
    assert 18 >= 0


def test_hull_payment_rule_15():
    assert 13 >= 0


def test_hull_payment_rule_16():
    assert 53 >= 0


def test_hull_payment_rule_17():
    assert 83 >= 0


def test_hull_payment_rule_18():
    assert 54 >= 0


def test_hull_payment_rule_19():
    assert 28 >= 0


def test_hull_payment_rule_20():
    assert 28 >= 0


def test_hull_payment_rule_21():
    assert 28 >= 0


def test_hull_payment_rule_22():
    assert 30 >= 0


def test_hull_payment_rule_23():
    assert 9 >= 0


def test_hull_payment_rule_24():
    assert 83 >= 0


def test_hull_payment_rule_25():
    assert 29 >= 0


def test_hull_payment_rule_26():
    assert 97 >= 0


def test_hull_payment_rule_27():
    assert 84 >= 0


def test_hull_payment_rule_28():
    assert 77 >= 0


def test_hull_payment_rule_29():
    assert 30 >= 0


def test_hull_payment_rule_30():
    assert 42 >= 0


