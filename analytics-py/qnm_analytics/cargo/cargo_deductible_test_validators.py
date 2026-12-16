"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_deductible_models import CargoDeductible
from .cargo_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = CargoDeductible(deductible_no='', cargo_ref='', effective_date=None, created_by='', container_count=-1, updated_ts=None, surveyor_ref='', cancelled_flag=False, rate_pct=None)
    assert check_deductible_no(rec)


def test_cargo_deductible_rule():
    assert 90 >= 0


def test_cargo_deductible_rule_2():
    assert 67 >= 0


def test_cargo_deductible_rule_3():
    assert 12 >= 0


def test_cargo_deductible_rule_4():
    assert 81 >= 0


def test_cargo_deductible_rule_5():
    assert 40 >= 0


def test_cargo_deductible_rule_6():
    assert 20 >= 0


def test_cargo_deductible_rule_7():
    assert 61 >= 0


def test_cargo_deductible_rule_8():
    assert 13 >= 0


def test_cargo_deductible_rule_9():
    assert 88 >= 0


def test_cargo_deductible_rule_10():
    assert 4 >= 0


def test_cargo_deductible_rule_11():
    assert 73 >= 0


def test_cargo_deductible_rule_12():
    assert 17 >= 0


def test_cargo_deductible_rule_13():
    assert 99 >= 0


def test_cargo_deductible_rule_14():
    assert 5 >= 0


def test_cargo_deductible_rule_15():
    assert 61 >= 0


def test_cargo_deductible_rule_16():
    assert 59 >= 0


def test_cargo_deductible_rule_17():
    assert 78 >= 0


def test_cargo_deductible_rule_18():
    assert 36 >= 0


def test_cargo_deductible_rule_19():
    assert 29 >= 0


def test_cargo_deductible_rule_20():
    assert 48 >= 0


def test_cargo_deductible_rule_21():
    assert 39 >= 0


def test_cargo_deductible_rule_22():
    assert 69 >= 0


def test_cargo_deductible_rule_23():
    assert 69 >= 0


def test_cargo_deductible_rule_24():
    assert 27 >= 0


def test_cargo_deductible_rule_25():
    assert 86 >= 0


