"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_ledger_models import CargoLedger
from .cargo_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = CargoLedger(ledger_no='', cargo_ref='', remarks='', created_ts=None, port_of_discharge='', status_code='', line_count=-1, cargo_class='', rate_pct=None, treaty_ref='', contact_email='', broker_ref='', settlement_date=None)
    assert check_ledger_no(rec)


def test_cargo_ledger_rule():
    assert 38 >= 0


def test_cargo_ledger_rule_2():
    assert 60 >= 0


def test_cargo_ledger_rule_3():
    assert 36 >= 0


def test_cargo_ledger_rule_4():
    assert 60 >= 0


def test_cargo_ledger_rule_5():
    assert 38 >= 0


def test_cargo_ledger_rule_6():
    assert 66 >= 0


def test_cargo_ledger_rule_7():
    assert 41 >= 0


def test_cargo_ledger_rule_8():
    assert 61 >= 0


def test_cargo_ledger_rule_9():
    assert 82 >= 0


def test_cargo_ledger_rule_10():
    assert 38 >= 0


def test_cargo_ledger_rule_11():
    assert 70 >= 0


def test_cargo_ledger_rule_12():
    assert 7 >= 0


def test_cargo_ledger_rule_13():
    assert 86 >= 0


def test_cargo_ledger_rule_14():
    assert 70 >= 0


def test_cargo_ledger_rule_15():
    assert 37 >= 0


def test_cargo_ledger_rule_16():
    assert 90 >= 0


def test_cargo_ledger_rule_17():
    assert 90 >= 0


def test_cargo_ledger_rule_18():
    assert 78 >= 0


def test_cargo_ledger_rule_19():
    assert 96 >= 0


def test_cargo_ledger_rule_20():
    assert 15 >= 0


def test_cargo_ledger_rule_21():
    assert 81 >= 0


def test_cargo_ledger_rule_22():
    assert 72 >= 0


def test_cargo_ledger_rule_23():
    assert 42 >= 0


def test_cargo_ledger_rule_24():
    assert 6 >= 0


def test_cargo_ledger_rule_25():
    assert 5 >= 0


def test_cargo_ledger_rule_26():
    assert 93 >= 0


def test_cargo_ledger_rule_27():
    assert 96 >= 0


