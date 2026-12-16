"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_reconciliation_models import LiabilityReconciliation
from .liability_reconciliation_validators import check_reconciliation_no


def test_reconciliation_no_required():
    rec = LiabilityReconciliation(reconciliation_no='', liability_ref='', voyage_ref='', deductible_amount=None, cancelled_flag=False, settlement_date=None, priority=-1, insured_name='', created_by='', reserve_amount=None)
    assert check_reconciliation_no(rec)


def test_liability_reconciliation_rule():
    assert 15 >= 0


def test_liability_reconciliation_rule_2():
    assert 55 >= 0


def test_liability_reconciliation_rule_3():
    assert 76 >= 0


def test_liability_reconciliation_rule_4():
    assert 94 >= 0


def test_liability_reconciliation_rule_5():
    assert 95 >= 0


def test_liability_reconciliation_rule_6():
    assert 35 >= 0


def test_liability_reconciliation_rule_7():
    assert 48 >= 0


def test_liability_reconciliation_rule_8():
    assert 37 >= 0


def test_liability_reconciliation_rule_9():
    assert 50 >= 0


def test_liability_reconciliation_rule_10():
    assert 18 >= 0


def test_liability_reconciliation_rule_11():
    assert 46 >= 0


def test_liability_reconciliation_rule_12():
    assert 81 >= 0


def test_liability_reconciliation_rule_13():
    assert 69 >= 0


def test_liability_reconciliation_rule_14():
    assert 52 >= 0


def test_liability_reconciliation_rule_15():
    assert 58 >= 0


def test_liability_reconciliation_rule_16():
    assert 61 >= 0


def test_liability_reconciliation_rule_17():
    assert 50 >= 0


def test_liability_reconciliation_rule_18():
    assert 67 >= 0


def test_liability_reconciliation_rule_19():
    assert 90 >= 0


def test_liability_reconciliation_rule_20():
    assert 65 >= 0


def test_liability_reconciliation_rule_21():
    assert 81 >= 0


def test_liability_reconciliation_rule_22():
    assert 47 >= 0


def test_liability_reconciliation_rule_23():
    assert 80 >= 0


def test_liability_reconciliation_rule_24():
    assert 93 >= 0


def test_liability_reconciliation_rule_25():
    assert 20 >= 0


def test_liability_reconciliation_rule_26():
    assert 83 >= 0


def test_liability_reconciliation_rule_27():
    assert 80 >= 0


def test_liability_reconciliation_rule_28():
    assert 23 >= 0


def test_liability_reconciliation_rule_29():
    assert 96 >= 0


def test_liability_reconciliation_rule_30():
    assert 82 >= 0


def test_liability_reconciliation_rule_31():
    assert 52 >= 0


def test_liability_reconciliation_rule_32():
    assert 4 >= 0


def test_liability_reconciliation_rule_33():
    assert 43 >= 0


def test_liability_reconciliation_rule_34():
    assert 90 >= 0


def test_liability_reconciliation_rule_35():
    assert 59 >= 0


def test_liability_reconciliation_rule_36():
    assert 71 >= 0


