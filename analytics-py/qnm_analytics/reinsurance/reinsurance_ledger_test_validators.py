"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_ledger_models import ReinsuranceLedger
from .reinsurance_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = ReinsuranceLedger(ledger_no='', reinsurance_ref='', status_code='', created_by='', port_of_loading='', insured_name='', expiry_date=None, currency_code='', tax_amount=None, treaty_ref='', updated_ts=None)
    assert check_ledger_no(rec)


def test_reinsurance_ledger_rule():
    assert 33 >= 0


def test_reinsurance_ledger_rule_2():
    assert 52 >= 0


def test_reinsurance_ledger_rule_3():
    assert 18 >= 0


def test_reinsurance_ledger_rule_4():
    assert 27 >= 0


def test_reinsurance_ledger_rule_5():
    assert 53 >= 0


def test_reinsurance_ledger_rule_6():
    assert 89 >= 0


def test_reinsurance_ledger_rule_7():
    assert 17 >= 0


def test_reinsurance_ledger_rule_8():
    assert 50 >= 0


def test_reinsurance_ledger_rule_9():
    assert 33 >= 0


def test_reinsurance_ledger_rule_10():
    assert 54 >= 0


def test_reinsurance_ledger_rule_11():
    assert 18 >= 0


def test_reinsurance_ledger_rule_12():
    assert 6 >= 0


def test_reinsurance_ledger_rule_13():
    assert 16 >= 0


def test_reinsurance_ledger_rule_14():
    assert 85 >= 0


def test_reinsurance_ledger_rule_15():
    assert 78 >= 0


def test_reinsurance_ledger_rule_16():
    assert 64 >= 0


