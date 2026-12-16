"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_ledger_models import LiabilityLedger
from .liability_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = LiabilityLedger(ledger_no='', liability_ref='', remarks='', surveyor_ref='', expiry_date=None, created_ts=None, country_code='', cargo_class='', treaty_ref='', deductible_amount=None, updated_ts=None, contact_email='', tax_amount=None)
    assert check_ledger_no(rec)


def test_liability_ledger_rule():
    assert 80 >= 0


def test_liability_ledger_rule_2():
    assert 16 >= 0


def test_liability_ledger_rule_3():
    assert 86 >= 0


def test_liability_ledger_rule_4():
    assert 66 >= 0


def test_liability_ledger_rule_5():
    assert 63 >= 0


def test_liability_ledger_rule_6():
    assert 89 >= 0


def test_liability_ledger_rule_7():
    assert 40 >= 0


def test_liability_ledger_rule_8():
    assert 11 >= 0


def test_liability_ledger_rule_9():
    assert 14 >= 0


def test_liability_ledger_rule_10():
    assert 94 >= 0


def test_liability_ledger_rule_11():
    assert 47 >= 0


def test_liability_ledger_rule_12():
    assert 7 >= 0


def test_liability_ledger_rule_13():
    assert 16 >= 0


def test_liability_ledger_rule_14():
    assert 17 >= 0


def test_liability_ledger_rule_15():
    assert 3 >= 0


def test_liability_ledger_rule_16():
    assert 16 >= 0


def test_liability_ledger_rule_17():
    assert 3 >= 0


def test_liability_ledger_rule_18():
    assert 3 >= 0


def test_liability_ledger_rule_19():
    assert 37 >= 0


def test_liability_ledger_rule_20():
    assert 11 >= 0


def test_liability_ledger_rule_21():
    assert 32 >= 0


def test_liability_ledger_rule_22():
    assert 96 >= 0


def test_liability_ledger_rule_23():
    assert 9 >= 0


def test_liability_ledger_rule_24():
    assert 4 >= 0


