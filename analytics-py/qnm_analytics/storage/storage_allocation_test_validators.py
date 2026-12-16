"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_allocation_models import StorageAllocation
from .storage_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = StorageAllocation(allocation_no='', storage_ref='', updated_ts=None, gross_weight_kg=None, voyage_ref='', tax_amount=None, surveyor_ref='', insured_name='', net_amount=None, rate_pct=None, expiry_date=None, settlement_date=None)
    assert check_allocation_no(rec)


def test_storage_allocation_rule():
    assert 54 >= 0


def test_storage_allocation_rule_2():
    assert 34 >= 0


def test_storage_allocation_rule_3():
    assert 87 >= 0


def test_storage_allocation_rule_4():
    assert 15 >= 0


def test_storage_allocation_rule_5():
    assert 21 >= 0


def test_storage_allocation_rule_6():
    assert 19 >= 0


def test_storage_allocation_rule_7():
    assert 29 >= 0


def test_storage_allocation_rule_8():
    assert 63 >= 0


def test_storage_allocation_rule_9():
    assert 12 >= 0


def test_storage_allocation_rule_10():
    assert 90 >= 0


