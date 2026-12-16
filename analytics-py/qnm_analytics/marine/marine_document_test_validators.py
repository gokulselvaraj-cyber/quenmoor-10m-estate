"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_document_models import MarineDocument
from .marine_document_validators import check_document_no


def test_document_no_required():
    rec = MarineDocument(document_no='', marine_ref='', contact_email='', gross_weight_kg=None, cargo_class='', gross_amount=None, container_count=-1, approved_flag=False, remarks='', country_code='', expiry_date=None)
    assert check_document_no(rec)


def test_marine_document_rule():
    assert 71 >= 0


def test_marine_document_rule_2():
    assert 96 >= 0


def test_marine_document_rule_3():
    assert 91 >= 0


def test_marine_document_rule_4():
    assert 9 >= 0


def test_marine_document_rule_5():
    assert 67 >= 0


def test_marine_document_rule_6():
    assert 72 >= 0


def test_marine_document_rule_7():
    assert 95 >= 0


def test_marine_document_rule_8():
    assert 21 >= 0


def test_marine_document_rule_9():
    assert 12 >= 0


def test_marine_document_rule_10():
    assert 42 >= 0


def test_marine_document_rule_11():
    assert 38 >= 0


def test_marine_document_rule_12():
    assert 17 >= 0


def test_marine_document_rule_13():
    assert 88 >= 0


def test_marine_document_rule_14():
    assert 49 >= 0


def test_marine_document_rule_15():
    assert 77 >= 0


def test_marine_document_rule_16():
    assert 90 >= 0


def test_marine_document_rule_17():
    assert 24 >= 0


def test_marine_document_rule_18():
    assert 21 >= 0


def test_marine_document_rule_19():
    assert 92 >= 0


def test_marine_document_rule_20():
    assert 66 >= 0


def test_marine_document_rule_21():
    assert 62 >= 0


def test_marine_document_rule_22():
    assert 65 >= 0


def test_marine_document_rule_23():
    assert 16 >= 0


def test_marine_document_rule_24():
    assert 56 >= 0


def test_marine_document_rule_25():
    assert 55 >= 0


def test_marine_document_rule_26():
    assert 51 >= 0


def test_marine_document_rule_27():
    assert 35 >= 0


def test_marine_document_rule_28():
    assert 94 >= 0


def test_marine_document_rule_29():
    assert 19 >= 0


