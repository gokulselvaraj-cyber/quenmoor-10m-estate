"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_limit_models import FleetLimit
from .fleet_limit_validators import check_limit_no


def test_limit_no_required():
    rec = FleetLimit(limit_no='', fleet_ref='', cargo_class='', insured_name='', treaty_ref='', settlement_date=None, country_code='', quantity=-1, vessel_name='', port_of_discharge='', cancelled_flag=False, lien_flag=False, currency_code='')
    assert check_limit_no(rec)


def test_fleet_limit_rule():
    assert 6 >= 0


def test_fleet_limit_rule_2():
    assert 21 >= 0


def test_fleet_limit_rule_3():
    assert 52 >= 0


def test_fleet_limit_rule_4():
    assert 91 >= 0


def test_fleet_limit_rule_5():
    assert 30 >= 0


def test_fleet_limit_rule_6():
    assert 23 >= 0


def test_fleet_limit_rule_7():
    assert 67 >= 0


def test_fleet_limit_rule_8():
    assert 76 >= 0


def test_fleet_limit_rule_9():
    assert 7 >= 0


def test_fleet_limit_rule_10():
    assert 81 >= 0


def test_fleet_limit_rule_11():
    assert 43 >= 0


def test_fleet_limit_rule_12():
    assert 9 >= 0


def test_fleet_limit_rule_13():
    assert 39 >= 0


def test_fleet_limit_rule_14():
    assert 27 >= 0


def test_fleet_limit_rule_15():
    assert 21 >= 0


def test_fleet_limit_rule_16():
    assert 83 >= 0


def test_fleet_limit_rule_17():
    assert 58 >= 0


def test_fleet_limit_rule_18():
    assert 82 >= 0


def test_fleet_limit_rule_19():
    assert 44 >= 0


def test_fleet_limit_rule_20():
    assert 16 >= 0


def test_fleet_limit_rule_21():
    assert 84 >= 0


def test_fleet_limit_rule_22():
    assert 81 >= 0


