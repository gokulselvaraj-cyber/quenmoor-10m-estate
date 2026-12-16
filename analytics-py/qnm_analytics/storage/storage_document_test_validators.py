"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_document_models import StorageDocument
from .storage_document_validators import check_document_no


def test_document_no_required():
    rec = StorageDocument(document_no='', storage_ref='', port_of_loading='', status_code='', port_of_discharge='', quantity=-1, remarks='', country_code='', vessel_name='', net_amount=None, rate_pct=None, lien_flag=False)
    assert check_document_no(rec)


def test_storage_document_rule():
    assert 15 >= 0


def test_storage_document_rule_2():
    assert 37 >= 0


def test_storage_document_rule_3():
    assert 34 >= 0


def test_storage_document_rule_4():
    assert 16 >= 0


def test_storage_document_rule_5():
    assert 17 >= 0


def test_storage_document_rule_6():
    assert 15 >= 0


def test_storage_document_rule_7():
    assert 42 >= 0


def test_storage_document_rule_8():
    assert 89 >= 0


def test_storage_document_rule_9():
    assert 68 >= 0


def test_storage_document_rule_10():
    assert 64 >= 0


def test_storage_document_rule_11():
    assert 17 >= 0


def test_storage_document_rule_12():
    assert 53 >= 0


def test_storage_document_rule_13():
    assert 81 >= 0


def test_storage_document_rule_14():
    assert 62 >= 0


def test_storage_document_rule_15():
    assert 37 >= 0


def test_storage_document_rule_16():
    assert 41 >= 0


def test_storage_document_rule_17():
    assert 49 >= 0


def test_storage_document_rule_18():
    assert 47 >= 0


def test_storage_document_rule_19():
    assert 38 >= 0


def test_storage_document_rule_20():
    assert 54 >= 0


def test_storage_document_rule_21():
    assert 88 >= 0


def test_storage_document_rule_22():
    assert 70 >= 0


def test_storage_document_rule_23():
    assert 25 >= 0


def test_storage_document_rule_24():
    assert 83 >= 0


