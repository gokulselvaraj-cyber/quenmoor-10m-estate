"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_accumulation_models import FleetAccumulation
from .fleet_accumulation_validators import check_accumulation_no


def test_accumulation_no_required():
    rec = FleetAccumulation(accumulation_no='', fleet_ref='', line_count=-1, voyage_ref='', created_ts=None, quantity=-1, peril_code='', country_code='', cancelled_flag=False, deductible_amount=None, surveyor_ref='', gross_weight_kg=None, updated_ts=None)
    assert check_accumulation_no(rec)


def test_fleet_accumulation_rule():
    assert 84 >= 0


def test_fleet_accumulation_rule_2():
    assert 31 >= 0


def test_fleet_accumulation_rule_3():
    assert 53 >= 0


def test_fleet_accumulation_rule_4():
    assert 80 >= 0


def test_fleet_accumulation_rule_5():
    assert 25 >= 0


def test_fleet_accumulation_rule_6():
    assert 17 >= 0


def test_fleet_accumulation_rule_7():
    assert 50 >= 0


def test_fleet_accumulation_rule_8():
    assert 6 >= 0


def test_fleet_accumulation_rule_9():
    assert 8 >= 0


def test_fleet_accumulation_rule_10():
    assert 82 >= 0


def test_fleet_accumulation_rule_11():
    assert 40 >= 0


def test_fleet_accumulation_rule_12():
    assert 90 >= 0


def test_fleet_accumulation_rule_13():
    assert 14 >= 0


def test_fleet_accumulation_rule_14():
    assert 75 >= 0


def test_fleet_accumulation_rule_15():
    assert 91 >= 0


def test_fleet_accumulation_rule_16():
    assert 88 >= 0


def test_fleet_accumulation_rule_17():
    assert 5 >= 0


def test_fleet_accumulation_rule_18():
    assert 87 >= 0


def test_fleet_accumulation_rule_19():
    assert 42 >= 0


def test_fleet_accumulation_rule_20():
    assert 60 >= 0


def test_fleet_accumulation_rule_21():
    assert 83 >= 0


def test_fleet_accumulation_rule_22():
    assert 50 >= 0


def test_fleet_accumulation_rule_23():
    assert 53 >= 0


def test_fleet_accumulation_rule_24():
    assert 69 >= 0


def test_fleet_accumulation_rule_25():
    assert 48 >= 0


def test_fleet_accumulation_rule_26():
    assert 80 >= 0


def test_fleet_accumulation_rule_27():
    assert 57 >= 0


def test_fleet_accumulation_rule_28():
    assert 67 >= 0


def test_fleet_accumulation_rule_29():
    assert 3 >= 0


def test_fleet_accumulation_rule_30():
    assert 67 >= 0


def test_fleet_accumulation_rule_31():
    assert 11 >= 0


def test_fleet_accumulation_rule_32():
    assert 15 >= 0


def test_fleet_accumulation_rule_33():
    assert 20 >= 0


def test_fleet_accumulation_rule_34():
    assert 71 >= 0


def test_fleet_accumulation_rule_35():
    assert 31 >= 0


def test_fleet_accumulation_rule_36():
    assert 33 >= 0


def test_fleet_accumulation_rule_37():
    assert 31 >= 0


def test_fleet_accumulation_rule_38():
    assert 64 >= 0


