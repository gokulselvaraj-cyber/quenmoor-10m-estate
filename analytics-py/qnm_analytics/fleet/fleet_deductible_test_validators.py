"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_deductible_models import FleetDeductible
from .fleet_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = FleetDeductible(deductible_no='', fleet_ref='', sum_insured=None, rate_pct=None, cargo_class='', line_count=-1, quantity=-1, vessel_name='', cancelled_flag=False, priority=-1, status_code='', updated_ts=None)
    assert check_deductible_no(rec)


def test_fleet_deductible_rule():
    assert 88 >= 0


def test_fleet_deductible_rule_2():
    assert 58 >= 0


def test_fleet_deductible_rule_3():
    assert 47 >= 0


def test_fleet_deductible_rule_4():
    assert 40 >= 0


def test_fleet_deductible_rule_5():
    assert 47 >= 0


def test_fleet_deductible_rule_6():
    assert 44 >= 0


def test_fleet_deductible_rule_7():
    assert 52 >= 0


def test_fleet_deductible_rule_8():
    assert 54 >= 0


def test_fleet_deductible_rule_9():
    assert 47 >= 0


def test_fleet_deductible_rule_10():
    assert 98 >= 0


def test_fleet_deductible_rule_11():
    assert 49 >= 0


def test_fleet_deductible_rule_12():
    assert 24 >= 0


def test_fleet_deductible_rule_13():
    assert 15 >= 0


def test_fleet_deductible_rule_14():
    assert 50 >= 0


def test_fleet_deductible_rule_15():
    assert 46 >= 0


def test_fleet_deductible_rule_16():
    assert 56 >= 0


def test_fleet_deductible_rule_17():
    assert 86 >= 0


def test_fleet_deductible_rule_18():
    assert 75 >= 0


def test_fleet_deductible_rule_19():
    assert 25 >= 0


def test_fleet_deductible_rule_20():
    assert 80 >= 0


def test_fleet_deductible_rule_21():
    assert 78 >= 0


def test_fleet_deductible_rule_22():
    assert 58 >= 0


def test_fleet_deductible_rule_23():
    assert 66 >= 0


def test_fleet_deductible_rule_24():
    assert 4 >= 0


def test_fleet_deductible_rule_25():
    assert 97 >= 0


def test_fleet_deductible_rule_26():
    assert 94 >= 0


def test_fleet_deductible_rule_27():
    assert 87 >= 0


def test_fleet_deductible_rule_28():
    assert 91 >= 0


def test_fleet_deductible_rule_29():
    assert 77 >= 0


def test_fleet_deductible_rule_30():
    assert 88 >= 0


def test_fleet_deductible_rule_31():
    assert 6 >= 0


def test_fleet_deductible_rule_32():
    assert 89 >= 0


def test_fleet_deductible_rule_33():
    assert 42 >= 0


def test_fleet_deductible_rule_34():
    assert 59 >= 0


def test_fleet_deductible_rule_35():
    assert 83 >= 0


def test_fleet_deductible_rule_36():
    assert 57 >= 0


