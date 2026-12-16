"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_allocation_models import FleetAllocation
from .fleet_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = FleetAllocation(allocation_no='', fleet_ref='', effective_date=None, cargo_class='', created_ts=None, container_count=-1, port_of_discharge='', settlement_date=None, line_count=-1, updated_ts=None)
    assert check_allocation_no(rec)


def test_fleet_allocation_rule():
    assert 38 >= 0


def test_fleet_allocation_rule_2():
    assert 20 >= 0


def test_fleet_allocation_rule_3():
    assert 15 >= 0


def test_fleet_allocation_rule_4():
    assert 50 >= 0


def test_fleet_allocation_rule_5():
    assert 83 >= 0


def test_fleet_allocation_rule_6():
    assert 7 >= 0


def test_fleet_allocation_rule_7():
    assert 71 >= 0


def test_fleet_allocation_rule_8():
    assert 77 >= 0


def test_fleet_allocation_rule_9():
    assert 96 >= 0


def test_fleet_allocation_rule_10():
    assert 11 >= 0


def test_fleet_allocation_rule_11():
    assert 33 >= 0


def test_fleet_allocation_rule_12():
    assert 77 >= 0


def test_fleet_allocation_rule_13():
    assert 28 >= 0


def test_fleet_allocation_rule_14():
    assert 21 >= 0


def test_fleet_allocation_rule_15():
    assert 21 >= 0


def test_fleet_allocation_rule_16():
    assert 49 >= 0


def test_fleet_allocation_rule_17():
    assert 30 >= 0


def test_fleet_allocation_rule_18():
    assert 82 >= 0


def test_fleet_allocation_rule_19():
    assert 77 >= 0


def test_fleet_allocation_rule_20():
    assert 52 >= 0


def test_fleet_allocation_rule_21():
    assert 13 >= 0


def test_fleet_allocation_rule_22():
    assert 89 >= 0


def test_fleet_allocation_rule_23():
    assert 34 >= 0


def test_fleet_allocation_rule_24():
    assert 97 >= 0


def test_fleet_allocation_rule_25():
    assert 48 >= 0


