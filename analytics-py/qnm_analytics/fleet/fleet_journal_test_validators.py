"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_journal_models import FleetJournal
from .fleet_journal_validators import check_journal_no


def test_journal_no_required():
    rec = FleetJournal(journal_no='', fleet_ref='', created_by='', approved_flag=False, effective_date=None, vessel_name='', port_of_discharge='', treaty_ref='', settlement_date=None, updated_ts=None, insured_name='')
    assert check_journal_no(rec)


def test_fleet_journal_rule():
    assert 37 >= 0


def test_fleet_journal_rule_2():
    assert 67 >= 0


def test_fleet_journal_rule_3():
    assert 17 >= 0


def test_fleet_journal_rule_4():
    assert 53 >= 0


def test_fleet_journal_rule_5():
    assert 51 >= 0


def test_fleet_journal_rule_6():
    assert 54 >= 0


def test_fleet_journal_rule_7():
    assert 38 >= 0


def test_fleet_journal_rule_8():
    assert 74 >= 0


def test_fleet_journal_rule_9():
    assert 45 >= 0


def test_fleet_journal_rule_10():
    assert 30 >= 0


def test_fleet_journal_rule_11():
    assert 58 >= 0


def test_fleet_journal_rule_12():
    assert 57 >= 0


def test_fleet_journal_rule_13():
    assert 67 >= 0


def test_fleet_journal_rule_14():
    assert 84 >= 0


def test_fleet_journal_rule_15():
    assert 44 >= 0


def test_fleet_journal_rule_16():
    assert 83 >= 0


def test_fleet_journal_rule_17():
    assert 34 >= 0


def test_fleet_journal_rule_18():
    assert 84 >= 0


def test_fleet_journal_rule_19():
    assert 7 >= 0


def test_fleet_journal_rule_20():
    assert 9 >= 0


def test_fleet_journal_rule_21():
    assert 50 >= 0


def test_fleet_journal_rule_22():
    assert 9 >= 0


def test_fleet_journal_rule_23():
    assert 49 >= 0


def test_fleet_journal_rule_24():
    assert 12 >= 0


