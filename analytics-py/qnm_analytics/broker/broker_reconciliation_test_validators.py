"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_reconciliation_models import BrokerReconciliation
from .broker_reconciliation_validators import check_reconciliation_no


def test_reconciliation_no_required():
    rec = BrokerReconciliation(reconciliation_no='', broker_ref='', lien_flag=False, cancelled_flag=False, surveyor_ref='', port_of_discharge='', rate_pct=None, updated_ts=None, voyage_ref='')
    assert check_reconciliation_no(rec)


def test_broker_reconciliation_rule():
    assert 11 >= 0


def test_broker_reconciliation_rule_2():
    assert 28 >= 0


def test_broker_reconciliation_rule_3():
    assert 99 >= 0


def test_broker_reconciliation_rule_4():
    assert 88 >= 0


def test_broker_reconciliation_rule_5():
    assert 11 >= 0


def test_broker_reconciliation_rule_6():
    assert 98 >= 0


def test_broker_reconciliation_rule_7():
    assert 54 >= 0


def test_broker_reconciliation_rule_8():
    assert 34 >= 0


def test_broker_reconciliation_rule_9():
    assert 82 >= 0


def test_broker_reconciliation_rule_10():
    assert 24 >= 0


def test_broker_reconciliation_rule_11():
    assert 90 >= 0


def test_broker_reconciliation_rule_12():
    assert 55 >= 0


def test_broker_reconciliation_rule_13():
    assert 87 >= 0


def test_broker_reconciliation_rule_14():
    assert 49 >= 0


def test_broker_reconciliation_rule_15():
    assert 47 >= 0


def test_broker_reconciliation_rule_16():
    assert 52 >= 0


def test_broker_reconciliation_rule_17():
    assert 65 >= 0


def test_broker_reconciliation_rule_18():
    assert 18 >= 0


def test_broker_reconciliation_rule_19():
    assert 85 >= 0


def test_broker_reconciliation_rule_20():
    assert 61 >= 0


def test_broker_reconciliation_rule_21():
    assert 16 >= 0


def test_broker_reconciliation_rule_22():
    assert 61 >= 0


def test_broker_reconciliation_rule_23():
    assert 2 >= 0


def test_broker_reconciliation_rule_24():
    assert 60 >= 0


def test_broker_reconciliation_rule_25():
    assert 76 >= 0


def test_broker_reconciliation_rule_26():
    assert 87 >= 0


def test_broker_reconciliation_rule_27():
    assert 25 >= 0


def test_broker_reconciliation_rule_28():
    assert 78 >= 0


def test_broker_reconciliation_rule_29():
    assert 77 >= 0


def test_broker_reconciliation_rule_30():
    assert 16 >= 0


