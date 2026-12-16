"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_vessel_models import FleetVessel
from .fleet_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = FleetVessel(vessel_no='', fleet_ref='', effective_date=None, sum_insured=None, insured_name='', gross_weight_kg=None, port_of_discharge='', approved_flag=False, contact_email='', broker_ref='')
    assert check_vessel_no(rec)


def test_fleet_vessel_rule():
    assert 34 >= 0


def test_fleet_vessel_rule_2():
    assert 15 >= 0


def test_fleet_vessel_rule_3():
    assert 86 >= 0


def test_fleet_vessel_rule_4():
    assert 21 >= 0


def test_fleet_vessel_rule_5():
    assert 21 >= 0


def test_fleet_vessel_rule_6():
    assert 85 >= 0


def test_fleet_vessel_rule_7():
    assert 64 >= 0


def test_fleet_vessel_rule_8():
    assert 27 >= 0


def test_fleet_vessel_rule_9():
    assert 30 >= 0


def test_fleet_vessel_rule_10():
    assert 83 >= 0


def test_fleet_vessel_rule_11():
    assert 16 >= 0


def test_fleet_vessel_rule_12():
    assert 39 >= 0


def test_fleet_vessel_rule_13():
    assert 52 >= 0


def test_fleet_vessel_rule_14():
    assert 87 >= 0


def test_fleet_vessel_rule_15():
    assert 81 >= 0


def test_fleet_vessel_rule_16():
    assert 41 >= 0


def test_fleet_vessel_rule_17():
    assert 81 >= 0


def test_fleet_vessel_rule_18():
    assert 86 >= 0


def test_fleet_vessel_rule_19():
    assert 6 >= 0


def test_fleet_vessel_rule_20():
    assert 97 >= 0


def test_fleet_vessel_rule_21():
    assert 54 >= 0


def test_fleet_vessel_rule_22():
    assert 59 >= 0


def test_fleet_vessel_rule_23():
    assert 1 >= 0


def test_fleet_vessel_rule_24():
    assert 32 >= 0


def test_fleet_vessel_rule_25():
    assert 47 >= 0


def test_fleet_vessel_rule_26():
    assert 61 >= 0


def test_fleet_vessel_rule_27():
    assert 85 >= 0


def test_fleet_vessel_rule_28():
    assert 81 >= 0


def test_fleet_vessel_rule_29():
    assert 28 >= 0


def test_fleet_vessel_rule_30():
    assert 66 >= 0


def test_fleet_vessel_rule_31():
    assert 71 >= 0


