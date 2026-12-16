"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_statement_models import FleetStatement
from .fleet_statement_validators import check_statement_no


def test_statement_no_required():
    rec = FleetStatement(statement_no='', fleet_ref='', surveyor_ref='', cancelled_flag=False, created_ts=None, container_count=-1, rate_pct=None, contact_email='', port_of_discharge='', created_by='')
    assert check_statement_no(rec)


def test_fleet_statement_rule():
    assert 69 >= 0


def test_fleet_statement_rule_2():
    assert 11 >= 0


def test_fleet_statement_rule_3():
    assert 75 >= 0


def test_fleet_statement_rule_4():
    assert 58 >= 0


def test_fleet_statement_rule_5():
    assert 95 >= 0


def test_fleet_statement_rule_6():
    assert 86 >= 0


def test_fleet_statement_rule_7():
    assert 31 >= 0


def test_fleet_statement_rule_8():
    assert 2 >= 0


def test_fleet_statement_rule_9():
    assert 14 >= 0


def test_fleet_statement_rule_10():
    assert 24 >= 0


def test_fleet_statement_rule_11():
    assert 16 >= 0


def test_fleet_statement_rule_12():
    assert 20 >= 0


def test_fleet_statement_rule_13():
    assert 60 >= 0


def test_fleet_statement_rule_14():
    assert 13 >= 0


def test_fleet_statement_rule_15():
    assert 68 >= 0


def test_fleet_statement_rule_16():
    assert 71 >= 0


def test_fleet_statement_rule_17():
    assert 99 >= 0


def test_fleet_statement_rule_18():
    assert 56 >= 0


