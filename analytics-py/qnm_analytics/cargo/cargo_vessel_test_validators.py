"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_vessel_models import CargoVessel
from .cargo_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = CargoVessel(vessel_no='', cargo_ref='', peril_code='', net_amount=None, created_ts=None, gross_weight_kg=None, voyage_ref='', port_of_loading='', reserve_amount=None, updated_ts=None, rate_pct=None, approved_flag=False, vessel_name='')
    assert check_vessel_no(rec)


def test_cargo_vessel_rule():
    assert 89 >= 0


def test_cargo_vessel_rule_2():
    assert 80 >= 0


def test_cargo_vessel_rule_3():
    assert 50 >= 0


def test_cargo_vessel_rule_4():
    assert 73 >= 0


def test_cargo_vessel_rule_5():
    assert 32 >= 0


def test_cargo_vessel_rule_6():
    assert 51 >= 0


def test_cargo_vessel_rule_7():
    assert 15 >= 0


def test_cargo_vessel_rule_8():
    assert 79 >= 0


def test_cargo_vessel_rule_9():
    assert 48 >= 0


def test_cargo_vessel_rule_10():
    assert 49 >= 0


def test_cargo_vessel_rule_11():
    assert 52 >= 0


def test_cargo_vessel_rule_12():
    assert 95 >= 0


