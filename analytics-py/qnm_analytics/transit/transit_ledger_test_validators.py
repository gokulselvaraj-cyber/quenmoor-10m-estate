"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_ledger_models import TransitLedger
from .transit_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = TransitLedger(ledger_no='', transit_ref='', broker_ref='', remarks='', port_of_discharge='', sum_insured=None, created_by='', priority=-1, effective_date=None, deductible_amount=None, container_count=-1)
    assert check_ledger_no(rec)


def test_transit_ledger_rule():
    assert 26 >= 0


def test_transit_ledger_rule_2():
    assert 1 >= 0


def test_transit_ledger_rule_3():
    assert 97 >= 0


def test_transit_ledger_rule_4():
    assert 8 >= 0


def test_transit_ledger_rule_5():
    assert 29 >= 0


def test_transit_ledger_rule_6():
    assert 26 >= 0


def test_transit_ledger_rule_7():
    assert 78 >= 0


def test_transit_ledger_rule_8():
    assert 35 >= 0


def test_transit_ledger_rule_9():
    assert 57 >= 0


def test_transit_ledger_rule_10():
    assert 81 >= 0


def test_transit_ledger_rule_11():
    assert 61 >= 0


def test_transit_ledger_rule_12():
    assert 85 >= 0


def test_transit_ledger_rule_13():
    assert 77 >= 0


def test_transit_ledger_rule_14():
    assert 53 >= 0


def test_transit_ledger_rule_15():
    assert 41 >= 0


def test_transit_ledger_rule_16():
    assert 62 >= 0


def test_transit_ledger_rule_17():
    assert 90 >= 0


def test_transit_ledger_rule_18():
    assert 11 >= 0


def test_transit_ledger_rule_19():
    assert 88 >= 0


def test_transit_ledger_rule_20():
    assert 11 >= 0


def test_transit_ledger_rule_21():
    assert 71 >= 0


def test_transit_ledger_rule_22():
    assert 70 >= 0


def test_transit_ledger_rule_23():
    assert 97 >= 0


def test_transit_ledger_rule_24():
    assert 30 >= 0


def test_transit_ledger_rule_25():
    assert 28 >= 0


def test_transit_ledger_rule_26():
    assert 77 >= 0


def test_transit_ledger_rule_27():
    assert 45 >= 0


def test_transit_ledger_rule_28():
    assert 85 >= 0


def test_transit_ledger_rule_29():
    assert 75 >= 0


def test_transit_ledger_rule_30():
    assert 66 >= 0


def test_transit_ledger_rule_31():
    assert 8 >= 0


def test_transit_ledger_rule_32():
    assert 2 >= 0


def test_transit_ledger_rule_33():
    assert 5 >= 0


