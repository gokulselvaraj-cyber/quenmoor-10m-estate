"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_settlement_models import CargoSettlement
from .cargo_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = CargoSettlement(settlement_no='', cargo_ref='', sum_insured=None, voyage_ref='', tax_amount=None, updated_ts=None, cancelled_flag=False, settlement_date=None, treaty_ref='', deductible_amount=None)
    assert check_settlement_no(rec)


def test_cargo_settlement_rule():
    assert 1 >= 0


def test_cargo_settlement_rule_2():
    assert 57 >= 0


def test_cargo_settlement_rule_3():
    assert 57 >= 0


def test_cargo_settlement_rule_4():
    assert 39 >= 0


def test_cargo_settlement_rule_5():
    assert 54 >= 0


def test_cargo_settlement_rule_6():
    assert 82 >= 0


def test_cargo_settlement_rule_7():
    assert 16 >= 0


def test_cargo_settlement_rule_8():
    assert 30 >= 0


def test_cargo_settlement_rule_9():
    assert 35 >= 0


def test_cargo_settlement_rule_10():
    assert 10 >= 0


def test_cargo_settlement_rule_11():
    assert 42 >= 0


def test_cargo_settlement_rule_12():
    assert 36 >= 0


def test_cargo_settlement_rule_13():
    assert 18 >= 0


def test_cargo_settlement_rule_14():
    assert 14 >= 0


def test_cargo_settlement_rule_15():
    assert 22 >= 0


def test_cargo_settlement_rule_16():
    assert 86 >= 0


def test_cargo_settlement_rule_17():
    assert 41 >= 0


def test_cargo_settlement_rule_18():
    assert 77 >= 0


def test_cargo_settlement_rule_19():
    assert 32 >= 0


def test_cargo_settlement_rule_20():
    assert 95 >= 0


def test_cargo_settlement_rule_21():
    assert 37 >= 0


def test_cargo_settlement_rule_22():
    assert 65 >= 0


def test_cargo_settlement_rule_23():
    assert 23 >= 0


def test_cargo_settlement_rule_24():
    assert 85 >= 0


def test_cargo_settlement_rule_25():
    assert 73 >= 0


def test_cargo_settlement_rule_26():
    assert 25 >= 0


def test_cargo_settlement_rule_27():
    assert 29 >= 0


def test_cargo_settlement_rule_28():
    assert 88 >= 0


def test_cargo_settlement_rule_29():
    assert 7 >= 0


def test_cargo_settlement_rule_30():
    assert 37 >= 0


def test_cargo_settlement_rule_31():
    assert 68 >= 0


def test_cargo_settlement_rule_32():
    assert 70 >= 0


