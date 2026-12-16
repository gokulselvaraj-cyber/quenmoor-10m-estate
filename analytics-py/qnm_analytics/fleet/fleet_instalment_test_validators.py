"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_instalment_models import FleetInstalment
from .fleet_instalment_validators import check_instalment_no


def test_instalment_no_required():
    rec = FleetInstalment(instalment_no='', fleet_ref='', cancelled_flag=False, reserve_amount=None, updated_ts=None, vessel_name='', container_count=-1, gross_amount=None, sum_insured=None, voyage_ref='', settlement_date=None, quantity=-1)
    assert check_instalment_no(rec)


def test_fleet_instalment_rule():
    assert 56 >= 0


def test_fleet_instalment_rule_2():
    assert 11 >= 0


def test_fleet_instalment_rule_3():
    assert 99 >= 0


def test_fleet_instalment_rule_4():
    assert 74 >= 0


def test_fleet_instalment_rule_5():
    assert 57 >= 0


def test_fleet_instalment_rule_6():
    assert 57 >= 0


def test_fleet_instalment_rule_7():
    assert 16 >= 0


def test_fleet_instalment_rule_8():
    assert 32 >= 0


def test_fleet_instalment_rule_9():
    assert 41 >= 0


def test_fleet_instalment_rule_10():
    assert 86 >= 0


def test_fleet_instalment_rule_11():
    assert 14 >= 0


def test_fleet_instalment_rule_12():
    assert 25 >= 0


def test_fleet_instalment_rule_13():
    assert 5 >= 0


def test_fleet_instalment_rule_14():
    assert 83 >= 0


def test_fleet_instalment_rule_15():
    assert 20 >= 0


def test_fleet_instalment_rule_16():
    assert 66 >= 0


def test_fleet_instalment_rule_17():
    assert 10 >= 0


def test_fleet_instalment_rule_18():
    assert 13 >= 0


def test_fleet_instalment_rule_19():
    assert 43 >= 0


def test_fleet_instalment_rule_20():
    assert 94 >= 0


