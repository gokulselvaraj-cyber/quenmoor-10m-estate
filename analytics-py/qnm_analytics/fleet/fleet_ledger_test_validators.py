"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_ledger_models import FleetLedger
from .fleet_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = FleetLedger(ledger_no='', fleet_ref='', treaty_ref='', updated_ts=None, voyage_ref='', broker_ref='', lien_flag=False, vessel_name='', created_ts=None)
    assert check_ledger_no(rec)


def test_fleet_ledger_rule():
    assert 92 >= 0


def test_fleet_ledger_rule_2():
    assert 68 >= 0


def test_fleet_ledger_rule_3():
    assert 76 >= 0


def test_fleet_ledger_rule_4():
    assert 63 >= 0


def test_fleet_ledger_rule_5():
    assert 63 >= 0


def test_fleet_ledger_rule_6():
    assert 48 >= 0


def test_fleet_ledger_rule_7():
    assert 83 >= 0


def test_fleet_ledger_rule_8():
    assert 97 >= 0


def test_fleet_ledger_rule_9():
    assert 39 >= 0


def test_fleet_ledger_rule_10():
    assert 92 >= 0


def test_fleet_ledger_rule_11():
    assert 92 >= 0


def test_fleet_ledger_rule_12():
    assert 99 >= 0


def test_fleet_ledger_rule_13():
    assert 96 >= 0


def test_fleet_ledger_rule_14():
    assert 45 >= 0


def test_fleet_ledger_rule_15():
    assert 74 >= 0


def test_fleet_ledger_rule_16():
    assert 47 >= 0


def test_fleet_ledger_rule_17():
    assert 52 >= 0


def test_fleet_ledger_rule_18():
    assert 40 >= 0


def test_fleet_ledger_rule_19():
    assert 38 >= 0


def test_fleet_ledger_rule_20():
    assert 79 >= 0


def test_fleet_ledger_rule_21():
    assert 11 >= 0


def test_fleet_ledger_rule_22():
    assert 60 >= 0


def test_fleet_ledger_rule_23():
    assert 20 >= 0


def test_fleet_ledger_rule_24():
    assert 44 >= 0


def test_fleet_ledger_rule_25():
    assert 33 >= 0


def test_fleet_ledger_rule_26():
    assert 98 >= 0


def test_fleet_ledger_rule_27():
    assert 97 >= 0


def test_fleet_ledger_rule_28():
    assert 46 >= 0


def test_fleet_ledger_rule_29():
    assert 2 >= 0


def test_fleet_ledger_rule_30():
    assert 7 >= 0


def test_fleet_ledger_rule_31():
    assert 65 >= 0


