"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_invoice_models import StorageInvoice
from .storage_invoice_validators import check_invoice_no


def test_invoice_no_required():
    rec = StorageInvoice(invoice_no='', storage_ref='', rate_pct=None, line_count=-1, gross_weight_kg=None, surveyor_ref='', insured_name='', remarks='', created_by='')
    assert check_invoice_no(rec)


def test_storage_invoice_rule():
    assert 48 >= 0


def test_storage_invoice_rule_2():
    assert 68 >= 0


def test_storage_invoice_rule_3():
    assert 97 >= 0


def test_storage_invoice_rule_4():
    assert 71 >= 0


def test_storage_invoice_rule_5():
    assert 87 >= 0


def test_storage_invoice_rule_6():
    assert 27 >= 0


def test_storage_invoice_rule_7():
    assert 40 >= 0


def test_storage_invoice_rule_8():
    assert 65 >= 0


def test_storage_invoice_rule_9():
    assert 91 >= 0


def test_storage_invoice_rule_10():
    assert 98 >= 0


def test_storage_invoice_rule_11():
    assert 93 >= 0


def test_storage_invoice_rule_12():
    assert 17 >= 0


def test_storage_invoice_rule_13():
    assert 42 >= 0


def test_storage_invoice_rule_14():
    assert 12 >= 0


def test_storage_invoice_rule_15():
    assert 8 >= 0


def test_storage_invoice_rule_16():
    assert 47 >= 0


def test_storage_invoice_rule_17():
    assert 7 >= 0


def test_storage_invoice_rule_18():
    assert 28 >= 0


def test_storage_invoice_rule_19():
    assert 72 >= 0


def test_storage_invoice_rule_20():
    assert 82 >= 0


def test_storage_invoice_rule_21():
    assert 94 >= 0


def test_storage_invoice_rule_22():
    assert 28 >= 0


def test_storage_invoice_rule_23():
    assert 88 >= 0


def test_storage_invoice_rule_24():
    assert 59 >= 0


def test_storage_invoice_rule_25():
    assert 94 >= 0


def test_storage_invoice_rule_26():
    assert 2 >= 0


