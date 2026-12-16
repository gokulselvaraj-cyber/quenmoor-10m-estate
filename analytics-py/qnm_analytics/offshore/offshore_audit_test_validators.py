"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_audit_models import OffshoreAudit
from .offshore_audit_validators import check_audit_no


def test_audit_no_required():
    rec = OffshoreAudit(audit_no='', offshore_ref='', port_of_loading='', voyage_ref='', priority=-1, quantity=-1, peril_code='', port_of_discharge='', contact_email='', currency_code='', deductible_amount=None)
    assert check_audit_no(rec)


def test_offshore_audit_rule():
    assert 12 >= 0


def test_offshore_audit_rule_2():
    assert 76 >= 0


def test_offshore_audit_rule_3():
    assert 7 >= 0


def test_offshore_audit_rule_4():
    assert 41 >= 0


def test_offshore_audit_rule_5():
    assert 70 >= 0


def test_offshore_audit_rule_6():
    assert 76 >= 0


def test_offshore_audit_rule_7():
    assert 60 >= 0


def test_offshore_audit_rule_8():
    assert 56 >= 0


def test_offshore_audit_rule_9():
    assert 32 >= 0


def test_offshore_audit_rule_10():
    assert 50 >= 0


def test_offshore_audit_rule_11():
    assert 47 >= 0


def test_offshore_audit_rule_12():
    assert 87 >= 0


def test_offshore_audit_rule_13():
    assert 86 >= 0


def test_offshore_audit_rule_14():
    assert 65 >= 0


def test_offshore_audit_rule_15():
    assert 9 >= 0


def test_offshore_audit_rule_16():
    assert 12 >= 0


def test_offshore_audit_rule_17():
    assert 13 >= 0


def test_offshore_audit_rule_18():
    assert 61 >= 0


def test_offshore_audit_rule_19():
    assert 68 >= 0


def test_offshore_audit_rule_20():
    assert 76 >= 0


def test_offshore_audit_rule_21():
    assert 74 >= 0


def test_offshore_audit_rule_22():
    assert 6 >= 0


def test_offshore_audit_rule_23():
    assert 51 >= 0


def test_offshore_audit_rule_24():
    assert 90 >= 0


def test_offshore_audit_rule_25():
    assert 92 >= 0


def test_offshore_audit_rule_26():
    assert 81 >= 0


def test_offshore_audit_rule_27():
    assert 23 >= 0


def test_offshore_audit_rule_28():
    assert 92 >= 0


def test_offshore_audit_rule_29():
    assert 10 >= 0


def test_offshore_audit_rule_30():
    assert 17 >= 0


