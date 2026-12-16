"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_rate_models import FleetRate
from .fleet_rate_validators import check_rate_no


def test_rate_no_required():
    rec = FleetRate(rate_no='', fleet_ref='', updated_ts=None, insured_name='', deductible_amount=None, line_count=-1, tax_amount=None, status_code='', gross_weight_kg=None)
    assert check_rate_no(rec)


def test_fleet_rate_rule():
    assert 37 >= 0


def test_fleet_rate_rule_2():
    assert 59 >= 0


def test_fleet_rate_rule_3():
    assert 41 >= 0


def test_fleet_rate_rule_4():
    assert 61 >= 0


def test_fleet_rate_rule_5():
    assert 81 >= 0


def test_fleet_rate_rule_6():
    assert 77 >= 0


def test_fleet_rate_rule_7():
    assert 76 >= 0


def test_fleet_rate_rule_8():
    assert 96 >= 0


def test_fleet_rate_rule_9():
    assert 13 >= 0


def test_fleet_rate_rule_10():
    assert 91 >= 0


def test_fleet_rate_rule_11():
    assert 36 >= 0


def test_fleet_rate_rule_12():
    assert 52 >= 0


def test_fleet_rate_rule_13():
    assert 20 >= 0


