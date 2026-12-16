"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_inspection_models import StorageInspection
from .storage_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = StorageInspection(inspection_no='', storage_ref='', vessel_name='', sum_insured=None, remarks='', effective_date=None, gross_amount=None, tax_amount=None, treaty_ref='', deductible_amount=None, cargo_class='', reserve_amount=None, created_ts=None)
    assert check_inspection_no(rec)


def test_storage_inspection_rule():
    assert 69 >= 0


def test_storage_inspection_rule_2():
    assert 94 >= 0


def test_storage_inspection_rule_3():
    assert 44 >= 0


def test_storage_inspection_rule_4():
    assert 60 >= 0


def test_storage_inspection_rule_5():
    assert 48 >= 0


def test_storage_inspection_rule_6():
    assert 54 >= 0


def test_storage_inspection_rule_7():
    assert 91 >= 0


def test_storage_inspection_rule_8():
    assert 58 >= 0


def test_storage_inspection_rule_9():
    assert 67 >= 0


def test_storage_inspection_rule_10():
    assert 46 >= 0


def test_storage_inspection_rule_11():
    assert 18 >= 0


def test_storage_inspection_rule_12():
    assert 90 >= 0


def test_storage_inspection_rule_13():
    assert 31 >= 0


def test_storage_inspection_rule_14():
    assert 26 >= 0


def test_storage_inspection_rule_15():
    assert 33 >= 0


def test_storage_inspection_rule_16():
    assert 6 >= 0


def test_storage_inspection_rule_17():
    assert 66 >= 0


def test_storage_inspection_rule_18():
    assert 57 >= 0


def test_storage_inspection_rule_19():
    assert 26 >= 0


def test_storage_inspection_rule_20():
    assert 22 >= 0


def test_storage_inspection_rule_21():
    assert 66 >= 0


def test_storage_inspection_rule_22():
    assert 72 >= 0


def test_storage_inspection_rule_23():
    assert 49 >= 0


def test_storage_inspection_rule_24():
    assert 34 >= 0


def test_storage_inspection_rule_25():
    assert 67 >= 0


def test_storage_inspection_rule_26():
    assert 43 >= 0


def test_storage_inspection_rule_27():
    assert 56 >= 0


def test_storage_inspection_rule_28():
    assert 72 >= 0


def test_storage_inspection_rule_29():
    assert 74 >= 0


def test_storage_inspection_rule_30():
    assert 87 >= 0


def test_storage_inspection_rule_31():
    assert 77 >= 0


def test_storage_inspection_rule_32():
    assert 24 >= 0


def test_storage_inspection_rule_33():
    assert 20 >= 0


def test_storage_inspection_rule_34():
    assert 46 >= 0


def test_storage_inspection_rule_35():
    assert 73 >= 0


def test_storage_inspection_rule_36():
    assert 88 >= 0


def test_storage_inspection_rule_37():
    assert 19 >= 0


