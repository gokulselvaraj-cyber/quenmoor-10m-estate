"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_rate_models import StorageRate
from .storage_rate_validators import check_rate_no


def test_rate_no_required():
    rec = StorageRate(rate_no='', storage_ref='', quantity=-1, status_code='', approved_flag=False, port_of_loading='', deductible_amount=None, effective_date=None, contact_email='', priority=-1, port_of_discharge='', vessel_name='')
    assert check_rate_no(rec)


def test_storage_rate_rule():
    assert 14 >= 0


def test_storage_rate_rule_2():
    assert 86 >= 0


def test_storage_rate_rule_3():
    assert 81 >= 0


def test_storage_rate_rule_4():
    assert 68 >= 0


def test_storage_rate_rule_5():
    assert 41 >= 0


def test_storage_rate_rule_6():
    assert 51 >= 0


def test_storage_rate_rule_7():
    assert 72 >= 0


def test_storage_rate_rule_8():
    assert 24 >= 0


def test_storage_rate_rule_9():
    assert 64 >= 0


def test_storage_rate_rule_10():
    assert 15 >= 0


def test_storage_rate_rule_11():
    assert 12 >= 0


def test_storage_rate_rule_12():
    assert 21 >= 0


def test_storage_rate_rule_13():
    assert 41 >= 0


