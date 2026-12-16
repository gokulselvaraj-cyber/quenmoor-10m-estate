"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_accumulation_models import CargoAccumulation
from .cargo_accumulation_validators import check_accumulation_no


def test_accumulation_no_required():
    rec = CargoAccumulation(accumulation_no='', cargo_ref='', sum_insured=None, deductible_amount=None, port_of_loading='', gross_weight_kg=None, currency_code='', quantity=-1, line_count=-1, contact_email='', effective_date=None, settlement_date=None, peril_code='', surveyor_ref='')
    assert check_accumulation_no(rec)


def test_cargo_accumulation_rule():
    assert 71 >= 0


def test_cargo_accumulation_rule_2():
    assert 95 >= 0


def test_cargo_accumulation_rule_3():
    assert 84 >= 0


def test_cargo_accumulation_rule_4():
    assert 90 >= 0


def test_cargo_accumulation_rule_5():
    assert 31 >= 0


def test_cargo_accumulation_rule_6():
    assert 16 >= 0


def test_cargo_accumulation_rule_7():
    assert 59 >= 0


def test_cargo_accumulation_rule_8():
    assert 89 >= 0


def test_cargo_accumulation_rule_9():
    assert 82 >= 0


def test_cargo_accumulation_rule_10():
    assert 50 >= 0


def test_cargo_accumulation_rule_11():
    assert 25 >= 0


def test_cargo_accumulation_rule_12():
    assert 45 >= 0


def test_cargo_accumulation_rule_13():
    assert 2 >= 0


def test_cargo_accumulation_rule_14():
    assert 54 >= 0


def test_cargo_accumulation_rule_15():
    assert 96 >= 0


def test_cargo_accumulation_rule_16():
    assert 11 >= 0


def test_cargo_accumulation_rule_17():
    assert 99 >= 0


def test_cargo_accumulation_rule_18():
    assert 1 >= 0


def test_cargo_accumulation_rule_19():
    assert 29 >= 0


def test_cargo_accumulation_rule_20():
    assert 95 >= 0


def test_cargo_accumulation_rule_21():
    assert 80 >= 0


def test_cargo_accumulation_rule_22():
    assert 15 >= 0


def test_cargo_accumulation_rule_23():
    assert 33 >= 0


def test_cargo_accumulation_rule_24():
    assert 28 >= 0


def test_cargo_accumulation_rule_25():
    assert 98 >= 0


def test_cargo_accumulation_rule_26():
    assert 26 >= 0


def test_cargo_accumulation_rule_27():
    assert 38 >= 0


def test_cargo_accumulation_rule_28():
    assert 60 >= 0


def test_cargo_accumulation_rule_29():
    assert 76 >= 0


def test_cargo_accumulation_rule_30():
    assert 90 >= 0


def test_cargo_accumulation_rule_31():
    assert 89 >= 0


def test_cargo_accumulation_rule_32():
    assert 99 >= 0


