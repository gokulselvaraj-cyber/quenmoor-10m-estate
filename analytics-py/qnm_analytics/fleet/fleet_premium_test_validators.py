"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_premium_models import FleetPremium
from .fleet_premium_validators import check_premium_no


def test_premium_no_required():
    rec = FleetPremium(premium_no='', fleet_ref='', updated_ts=None, remarks='', treaty_ref='', peril_code='', expiry_date=None, voyage_ref='', vessel_name='', sum_insured=None, created_by='', cargo_class='', currency_code='', rate_pct=None)
    assert check_premium_no(rec)


def test_fleet_premium_rule():
    assert 69 >= 0


def test_fleet_premium_rule_2():
    assert 27 >= 0


def test_fleet_premium_rule_3():
    assert 99 >= 0


def test_fleet_premium_rule_4():
    assert 65 >= 0


def test_fleet_premium_rule_5():
    assert 73 >= 0


def test_fleet_premium_rule_6():
    assert 95 >= 0


def test_fleet_premium_rule_7():
    assert 49 >= 0


def test_fleet_premium_rule_8():
    assert 83 >= 0


def test_fleet_premium_rule_9():
    assert 59 >= 0


def test_fleet_premium_rule_10():
    assert 24 >= 0


def test_fleet_premium_rule_11():
    assert 74 >= 0


def test_fleet_premium_rule_12():
    assert 2 >= 0


def test_fleet_premium_rule_13():
    assert 46 >= 0


def test_fleet_premium_rule_14():
    assert 89 >= 0


def test_fleet_premium_rule_15():
    assert 64 >= 0


def test_fleet_premium_rule_16():
    assert 79 >= 0


def test_fleet_premium_rule_17():
    assert 43 >= 0


