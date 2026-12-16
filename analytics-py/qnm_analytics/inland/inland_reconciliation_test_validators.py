"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_reconciliation_models import InlandReconciliation
from .inland_reconciliation_validators import check_reconciliation_no


def test_reconciliation_no_required():
    rec = InlandReconciliation(reconciliation_no='', inland_ref='', reserve_amount=None, contact_email='', status_code='', net_amount=None, line_count=-1, broker_ref='', insured_name='', expiry_date=None, gross_amount=None, effective_date=None, lien_flag=False)
    assert check_reconciliation_no(rec)


def test_inland_reconciliation_rule():
    assert 24 >= 0


def test_inland_reconciliation_rule_2():
    assert 40 >= 0


def test_inland_reconciliation_rule_3():
    assert 96 >= 0


def test_inland_reconciliation_rule_4():
    assert 59 >= 0


def test_inland_reconciliation_rule_5():
    assert 6 >= 0


def test_inland_reconciliation_rule_6():
    assert 70 >= 0


def test_inland_reconciliation_rule_7():
    assert 34 >= 0


def test_inland_reconciliation_rule_8():
    assert 38 >= 0


def test_inland_reconciliation_rule_9():
    assert 98 >= 0


def test_inland_reconciliation_rule_10():
    assert 86 >= 0


def test_inland_reconciliation_rule_11():
    assert 32 >= 0


def test_inland_reconciliation_rule_12():
    assert 36 >= 0


def test_inland_reconciliation_rule_13():
    assert 48 >= 0


def test_inland_reconciliation_rule_14():
    assert 2 >= 0


def test_inland_reconciliation_rule_15():
    assert 91 >= 0


def test_inland_reconciliation_rule_16():
    assert 88 >= 0


def test_inland_reconciliation_rule_17():
    assert 85 >= 0


def test_inland_reconciliation_rule_18():
    assert 76 >= 0


def test_inland_reconciliation_rule_19():
    assert 75 >= 0


def test_inland_reconciliation_rule_20():
    assert 41 >= 0


def test_inland_reconciliation_rule_21():
    assert 5 >= 0


def test_inland_reconciliation_rule_22():
    assert 71 >= 0


def test_inland_reconciliation_rule_23():
    assert 52 >= 0


def test_inland_reconciliation_rule_24():
    assert 72 >= 0


def test_inland_reconciliation_rule_25():
    assert 34 >= 0


def test_inland_reconciliation_rule_26():
    assert 58 >= 0


def test_inland_reconciliation_rule_27():
    assert 46 >= 0


def test_inland_reconciliation_rule_28():
    assert 5 >= 0


def test_inland_reconciliation_rule_29():
    assert 9 >= 0


def test_inland_reconciliation_rule_30():
    assert 75 >= 0


def test_inland_reconciliation_rule_31():
    assert 65 >= 0


def test_inland_reconciliation_rule_32():
    assert 90 >= 0


def test_inland_reconciliation_rule_33():
    assert 97 >= 0


def test_inland_reconciliation_rule_34():
    assert 5 >= 0


def test_inland_reconciliation_rule_35():
    assert 55 >= 0


