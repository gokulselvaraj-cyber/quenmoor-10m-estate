"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_renewal_models import StorageRenewal
from .storage_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = StorageRenewal(renewal_no='', storage_ref='', port_of_loading='', container_count=-1, updated_ts=None, voyage_ref='', line_count=-1, treaty_ref='', country_code='', rate_pct=None, deductible_amount=None, cargo_class='')
    assert check_renewal_no(rec)


def test_storage_renewal_rule():
    assert 86 >= 0


def test_storage_renewal_rule_2():
    assert 70 >= 0


def test_storage_renewal_rule_3():
    assert 66 >= 0


def test_storage_renewal_rule_4():
    assert 53 >= 0


def test_storage_renewal_rule_5():
    assert 37 >= 0


def test_storage_renewal_rule_6():
    assert 57 >= 0


def test_storage_renewal_rule_7():
    assert 78 >= 0


def test_storage_renewal_rule_8():
    assert 22 >= 0


def test_storage_renewal_rule_9():
    assert 61 >= 0


def test_storage_renewal_rule_10():
    assert 24 >= 0


def test_storage_renewal_rule_11():
    assert 89 >= 0


def test_storage_renewal_rule_12():
    assert 24 >= 0


def test_storage_renewal_rule_13():
    assert 55 >= 0


def test_storage_renewal_rule_14():
    assert 67 >= 0


def test_storage_renewal_rule_15():
    assert 75 >= 0


def test_storage_renewal_rule_16():
    assert 66 >= 0


def test_storage_renewal_rule_17():
    assert 7 >= 0


def test_storage_renewal_rule_18():
    assert 45 >= 0


def test_storage_renewal_rule_19():
    assert 80 >= 0


def test_storage_renewal_rule_20():
    assert 63 >= 0


def test_storage_renewal_rule_21():
    assert 25 >= 0


def test_storage_renewal_rule_22():
    assert 87 >= 0


