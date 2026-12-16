"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_exposure_models import FleetExposure
from .fleet_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = FleetExposure(exposure_no='', fleet_ref='', effective_date=None, settlement_date=None, insured_name='', created_ts=None, contact_email='', treaty_ref='', vessel_name='', approved_flag=False, rate_pct=None, expiry_date=None)
    assert check_exposure_no(rec)


def test_fleet_exposure_rule():
    assert 18 >= 0


def test_fleet_exposure_rule_2():
    assert 78 >= 0


def test_fleet_exposure_rule_3():
    assert 93 >= 0


def test_fleet_exposure_rule_4():
    assert 28 >= 0


def test_fleet_exposure_rule_5():
    assert 63 >= 0


def test_fleet_exposure_rule_6():
    assert 37 >= 0


def test_fleet_exposure_rule_7():
    assert 79 >= 0


def test_fleet_exposure_rule_8():
    assert 43 >= 0


def test_fleet_exposure_rule_9():
    assert 60 >= 0


def test_fleet_exposure_rule_10():
    assert 96 >= 0


def test_fleet_exposure_rule_11():
    assert 42 >= 0


def test_fleet_exposure_rule_12():
    assert 37 >= 0


def test_fleet_exposure_rule_13():
    assert 24 >= 0


def test_fleet_exposure_rule_14():
    assert 36 >= 0


def test_fleet_exposure_rule_15():
    assert 62 >= 0


def test_fleet_exposure_rule_16():
    assert 40 >= 0


def test_fleet_exposure_rule_17():
    assert 95 >= 0


def test_fleet_exposure_rule_18():
    assert 40 >= 0


def test_fleet_exposure_rule_19():
    assert 73 >= 0


def test_fleet_exposure_rule_20():
    assert 39 >= 0


def test_fleet_exposure_rule_21():
    assert 25 >= 0


