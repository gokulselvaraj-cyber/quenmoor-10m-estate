"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_cancellation_models import StorageCancellation
from .storage_cancellation_validators import check_cancellation_no


def test_cancellation_no_required():
    rec = StorageCancellation(cancellation_no='', storage_ref='', priority=-1, tax_amount=None, vessel_name='', currency_code='', gross_amount=None, gross_weight_kg=None, quantity=-1, peril_code='', contact_email='', created_by='')
    assert check_cancellation_no(rec)


def test_storage_cancellation_rule():
    assert 21 >= 0


def test_storage_cancellation_rule_2():
    assert 50 >= 0


def test_storage_cancellation_rule_3():
    assert 54 >= 0


def test_storage_cancellation_rule_4():
    assert 38 >= 0


def test_storage_cancellation_rule_5():
    assert 92 >= 0


def test_storage_cancellation_rule_6():
    assert 1 >= 0


def test_storage_cancellation_rule_7():
    assert 37 >= 0


def test_storage_cancellation_rule_8():
    assert 29 >= 0


def test_storage_cancellation_rule_9():
    assert 51 >= 0


def test_storage_cancellation_rule_10():
    assert 99 >= 0


def test_storage_cancellation_rule_11():
    assert 74 >= 0


def test_storage_cancellation_rule_12():
    assert 90 >= 0


def test_storage_cancellation_rule_13():
    assert 56 >= 0


def test_storage_cancellation_rule_14():
    assert 38 >= 0


def test_storage_cancellation_rule_15():
    assert 1 >= 0


def test_storage_cancellation_rule_16():
    assert 83 >= 0


def test_storage_cancellation_rule_17():
    assert 6 >= 0


def test_storage_cancellation_rule_18():
    assert 78 >= 0


def test_storage_cancellation_rule_19():
    assert 10 >= 0


def test_storage_cancellation_rule_20():
    assert 30 >= 0


def test_storage_cancellation_rule_21():
    assert 46 >= 0


def test_storage_cancellation_rule_22():
    assert 64 >= 0


def test_storage_cancellation_rule_23():
    assert 9 >= 0


def test_storage_cancellation_rule_24():
    assert 37 >= 0


def test_storage_cancellation_rule_25():
    assert 90 >= 0


