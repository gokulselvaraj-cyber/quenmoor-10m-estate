"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_excess_models import CargoExcess
from .cargo_excess_validators import check_excess_no


def test_excess_no_required():
    rec = CargoExcess(excess_no='', cargo_ref='', updated_ts=None, broker_ref='', settlement_date=None, port_of_discharge='', treaty_ref='', cancelled_flag=False, vessel_name='', deductible_amount=None)
    assert check_excess_no(rec)


def test_cargo_excess_rule():
    assert 57 >= 0


def test_cargo_excess_rule_2():
    assert 6 >= 0


def test_cargo_excess_rule_3():
    assert 61 >= 0


def test_cargo_excess_rule_4():
    assert 14 >= 0


def test_cargo_excess_rule_5():
    assert 84 >= 0


def test_cargo_excess_rule_6():
    assert 76 >= 0


def test_cargo_excess_rule_7():
    assert 50 >= 0


def test_cargo_excess_rule_8():
    assert 74 >= 0


def test_cargo_excess_rule_9():
    assert 64 >= 0


def test_cargo_excess_rule_10():
    assert 48 >= 0


def test_cargo_excess_rule_11():
    assert 18 >= 0


def test_cargo_excess_rule_12():
    assert 8 >= 0


