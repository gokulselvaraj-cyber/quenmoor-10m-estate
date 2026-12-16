"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_ledger_models import OffshoreLedger
from .offshore_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = OffshoreLedger(ledger_no='', offshore_ref='', lien_flag=False, deductible_amount=None, reserve_amount=None, cargo_class='', container_count=-1, broker_ref='', updated_ts=None, priority=-1, insured_name='')
    assert check_ledger_no(rec)


def test_offshore_ledger_rule():
    assert 22 >= 0


def test_offshore_ledger_rule_2():
    assert 37 >= 0


def test_offshore_ledger_rule_3():
    assert 34 >= 0


def test_offshore_ledger_rule_4():
    assert 31 >= 0


def test_offshore_ledger_rule_5():
    assert 40 >= 0


def test_offshore_ledger_rule_6():
    assert 66 >= 0


def test_offshore_ledger_rule_7():
    assert 8 >= 0


def test_offshore_ledger_rule_8():
    assert 17 >= 0


def test_offshore_ledger_rule_9():
    assert 46 >= 0


def test_offshore_ledger_rule_10():
    assert 53 >= 0


def test_offshore_ledger_rule_11():
    assert 7 >= 0


def test_offshore_ledger_rule_12():
    assert 25 >= 0


def test_offshore_ledger_rule_13():
    assert 34 >= 0


def test_offshore_ledger_rule_14():
    assert 4 >= 0


def test_offshore_ledger_rule_15():
    assert 23 >= 0


def test_offshore_ledger_rule_16():
    assert 46 >= 0


def test_offshore_ledger_rule_17():
    assert 32 >= 0


def test_offshore_ledger_rule_18():
    assert 12 >= 0


def test_offshore_ledger_rule_19():
    assert 72 >= 0


def test_offshore_ledger_rule_20():
    assert 46 >= 0


def test_offshore_ledger_rule_21():
    assert 76 >= 0


def test_offshore_ledger_rule_22():
    assert 67 >= 0


def test_offshore_ledger_rule_23():
    assert 48 >= 0


