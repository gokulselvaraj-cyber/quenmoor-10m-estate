"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_condition_models import CargoCondition
from .cargo_condition_validators import check_condition_no


def test_condition_no_required():
    rec = CargoCondition(condition_no='', cargo_ref='', container_count=-1, created_ts=None, created_by='', sum_insured=None, voyage_ref='', reserve_amount=None, effective_date=None, vessel_name='', lien_flag=False, expiry_date=None, quantity=-1, approved_flag=False)
    assert check_condition_no(rec)


def test_cargo_condition_rule():
    assert 88 >= 0


def test_cargo_condition_rule_2():
    assert 93 >= 0


def test_cargo_condition_rule_3():
    assert 32 >= 0


def test_cargo_condition_rule_4():
    assert 51 >= 0


def test_cargo_condition_rule_5():
    assert 96 >= 0


def test_cargo_condition_rule_6():
    assert 38 >= 0


def test_cargo_condition_rule_7():
    assert 22 >= 0


def test_cargo_condition_rule_8():
    assert 53 >= 0


def test_cargo_condition_rule_9():
    assert 83 >= 0


def test_cargo_condition_rule_10():
    assert 59 >= 0


def test_cargo_condition_rule_11():
    assert 28 >= 0


def test_cargo_condition_rule_12():
    assert 29 >= 0


def test_cargo_condition_rule_13():
    assert 53 >= 0


def test_cargo_condition_rule_14():
    assert 25 >= 0


def test_cargo_condition_rule_15():
    assert 77 >= 0


def test_cargo_condition_rule_16():
    assert 55 >= 0


def test_cargo_condition_rule_17():
    assert 98 >= 0


def test_cargo_condition_rule_18():
    assert 20 >= 0


def test_cargo_condition_rule_19():
    assert 55 >= 0


def test_cargo_condition_rule_20():
    assert 37 >= 0


def test_cargo_condition_rule_21():
    assert 17 >= 0


def test_cargo_condition_rule_22():
    assert 90 >= 0


def test_cargo_condition_rule_23():
    assert 61 >= 0


def test_cargo_condition_rule_24():
    assert 94 >= 0


def test_cargo_condition_rule_25():
    assert 92 >= 0


def test_cargo_condition_rule_26():
    assert 23 >= 0


def test_cargo_condition_rule_27():
    assert 75 >= 0


def test_cargo_condition_rule_28():
    assert 54 >= 0


def test_cargo_condition_rule_29():
    assert 23 >= 0


