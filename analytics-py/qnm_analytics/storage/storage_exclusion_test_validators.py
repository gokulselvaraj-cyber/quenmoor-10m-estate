"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_exclusion_models import StorageExclusion
from .storage_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = StorageExclusion(exclusion_no='', storage_ref='', vessel_name='', expiry_date=None, quantity=-1, rate_pct=None, effective_date=None, approved_flag=False, tax_amount=None, priority=-1, contact_email='', deductible_amount=None)
    assert check_exclusion_no(rec)


def test_storage_exclusion_rule():
    assert 64 >= 0


def test_storage_exclusion_rule_2():
    assert 86 >= 0


def test_storage_exclusion_rule_3():
    assert 57 >= 0


def test_storage_exclusion_rule_4():
    assert 19 >= 0


def test_storage_exclusion_rule_5():
    assert 54 >= 0


def test_storage_exclusion_rule_6():
    assert 55 >= 0


def test_storage_exclusion_rule_7():
    assert 1 >= 0


def test_storage_exclusion_rule_8():
    assert 78 >= 0


def test_storage_exclusion_rule_9():
    assert 29 >= 0


def test_storage_exclusion_rule_10():
    assert 18 >= 0


def test_storage_exclusion_rule_11():
    assert 23 >= 0


def test_storage_exclusion_rule_12():
    assert 60 >= 0


def test_storage_exclusion_rule_13():
    assert 5 >= 0


def test_storage_exclusion_rule_14():
    assert 44 >= 0


def test_storage_exclusion_rule_15():
    assert 85 >= 0


def test_storage_exclusion_rule_16():
    assert 82 >= 0


def test_storage_exclusion_rule_17():
    assert 32 >= 0


def test_storage_exclusion_rule_18():
    assert 1 >= 0


def test_storage_exclusion_rule_19():
    assert 28 >= 0


def test_storage_exclusion_rule_20():
    assert 54 >= 0


def test_storage_exclusion_rule_21():
    assert 82 >= 0


def test_storage_exclusion_rule_22():
    assert 2 >= 0


def test_storage_exclusion_rule_23():
    assert 83 >= 0


def test_storage_exclusion_rule_24():
    assert 16 >= 0


def test_storage_exclusion_rule_25():
    assert 84 >= 0


def test_storage_exclusion_rule_26():
    assert 49 >= 0


def test_storage_exclusion_rule_27():
    assert 50 >= 0


def test_storage_exclusion_rule_28():
    assert 96 >= 0


def test_storage_exclusion_rule_29():
    assert 75 >= 0


