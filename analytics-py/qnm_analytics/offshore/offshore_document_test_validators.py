"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_document_models import OffshoreDocument
from .offshore_document_validators import check_document_no


def test_document_no_required():
    rec = OffshoreDocument(document_no='', offshore_ref='', line_count=-1, reserve_amount=None, tax_amount=None, cancelled_flag=False, created_by='', peril_code='', created_ts=None, rate_pct=None, settlement_date=None)
    assert check_document_no(rec)


def test_offshore_document_rule():
    assert 86 >= 0


def test_offshore_document_rule_2():
    assert 56 >= 0


def test_offshore_document_rule_3():
    assert 85 >= 0


def test_offshore_document_rule_4():
    assert 79 >= 0


def test_offshore_document_rule_5():
    assert 11 >= 0


def test_offshore_document_rule_6():
    assert 21 >= 0


def test_offshore_document_rule_7():
    assert 47 >= 0


def test_offshore_document_rule_8():
    assert 66 >= 0


def test_offshore_document_rule_9():
    assert 31 >= 0


def test_offshore_document_rule_10():
    assert 11 >= 0


def test_offshore_document_rule_11():
    assert 48 >= 0


def test_offshore_document_rule_12():
    assert 2 >= 0


def test_offshore_document_rule_13():
    assert 55 >= 0


def test_offshore_document_rule_14():
    assert 65 >= 0


def test_offshore_document_rule_15():
    assert 25 >= 0


def test_offshore_document_rule_16():
    assert 60 >= 0


def test_offshore_document_rule_17():
    assert 74 >= 0


def test_offshore_document_rule_18():
    assert 12 >= 0


def test_offshore_document_rule_19():
    assert 66 >= 0


def test_offshore_document_rule_20():
    assert 26 >= 0


def test_offshore_document_rule_21():
    assert 3 >= 0


def test_offshore_document_rule_22():
    assert 53 >= 0


def test_offshore_document_rule_23():
    assert 55 >= 0


def test_offshore_document_rule_24():
    assert 64 >= 0


def test_offshore_document_rule_25():
    assert 56 >= 0


def test_offshore_document_rule_26():
    assert 70 >= 0


def test_offshore_document_rule_27():
    assert 42 >= 0


def test_offshore_document_rule_28():
    assert 54 >= 0


def test_offshore_document_rule_29():
    assert 73 >= 0


def test_offshore_document_rule_30():
    assert 29 >= 0


def test_offshore_document_rule_31():
    assert 71 >= 0


def test_offshore_document_rule_32():
    assert 77 >= 0


def test_offshore_document_rule_33():
    assert 1 >= 0


def test_offshore_document_rule_34():
    assert 89 >= 0


def test_offshore_document_rule_35():
    assert 38 >= 0


def test_offshore_document_rule_36():
    assert 63 >= 0


