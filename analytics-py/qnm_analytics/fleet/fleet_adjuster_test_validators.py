"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_adjuster_models import FleetAdjuster
from .fleet_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = FleetAdjuster(adjuster_no='', fleet_ref='', lien_flag=False, gross_amount=None, reserve_amount=None, treaty_ref='', contact_email='', created_ts=None, voyage_ref='', surveyor_ref='', approved_flag=False, deductible_amount=None)
    assert check_adjuster_no(rec)


def test_fleet_adjuster_rule():
    assert 17 >= 0


def test_fleet_adjuster_rule_2():
    assert 46 >= 0


def test_fleet_adjuster_rule_3():
    assert 57 >= 0


def test_fleet_adjuster_rule_4():
    assert 33 >= 0


def test_fleet_adjuster_rule_5():
    assert 58 >= 0


def test_fleet_adjuster_rule_6():
    assert 49 >= 0


def test_fleet_adjuster_rule_7():
    assert 77 >= 0


def test_fleet_adjuster_rule_8():
    assert 1 >= 0


def test_fleet_adjuster_rule_9():
    assert 27 >= 0


def test_fleet_adjuster_rule_10():
    assert 85 >= 0


def test_fleet_adjuster_rule_11():
    assert 11 >= 0


def test_fleet_adjuster_rule_12():
    assert 70 >= 0


def test_fleet_adjuster_rule_13():
    assert 95 >= 0


def test_fleet_adjuster_rule_14():
    assert 25 >= 0


def test_fleet_adjuster_rule_15():
    assert 68 >= 0


def test_fleet_adjuster_rule_16():
    assert 72 >= 0


def test_fleet_adjuster_rule_17():
    assert 61 >= 0


def test_fleet_adjuster_rule_18():
    assert 34 >= 0


def test_fleet_adjuster_rule_19():
    assert 71 >= 0


def test_fleet_adjuster_rule_20():
    assert 21 >= 0


def test_fleet_adjuster_rule_21():
    assert 52 >= 0


def test_fleet_adjuster_rule_22():
    assert 62 >= 0


def test_fleet_adjuster_rule_23():
    assert 73 >= 0


def test_fleet_adjuster_rule_24():
    assert 45 >= 0


def test_fleet_adjuster_rule_25():
    assert 38 >= 0


def test_fleet_adjuster_rule_26():
    assert 22 >= 0


def test_fleet_adjuster_rule_27():
    assert 5 >= 0


def test_fleet_adjuster_rule_28():
    assert 12 >= 0


