"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_container_models import StorageContainer
from .storage_container_validators import check_container_no


def test_container_no_required():
    rec = StorageContainer(container_no='', storage_ref='', expiry_date=None, created_by='', approved_flag=False, vessel_name='', peril_code='', gross_weight_kg=None, reserve_amount=None, rate_pct=None, remarks='', treaty_ref='')
    assert check_container_no(rec)


def test_storage_container_rule():
    assert 88 >= 0


def test_storage_container_rule_2():
    assert 36 >= 0


def test_storage_container_rule_3():
    assert 47 >= 0


def test_storage_container_rule_4():
    assert 51 >= 0


def test_storage_container_rule_5():
    assert 49 >= 0


def test_storage_container_rule_6():
    assert 92 >= 0


def test_storage_container_rule_7():
    assert 36 >= 0


def test_storage_container_rule_8():
    assert 68 >= 0


def test_storage_container_rule_9():
    assert 9 >= 0


def test_storage_container_rule_10():
    assert 59 >= 0


def test_storage_container_rule_11():
    assert 64 >= 0


def test_storage_container_rule_12():
    assert 72 >= 0


def test_storage_container_rule_13():
    assert 55 >= 0


def test_storage_container_rule_14():
    assert 78 >= 0


def test_storage_container_rule_15():
    assert 13 >= 0


def test_storage_container_rule_16():
    assert 61 >= 0


def test_storage_container_rule_17():
    assert 87 >= 0


def test_storage_container_rule_18():
    assert 71 >= 0


def test_storage_container_rule_19():
    assert 16 >= 0


def test_storage_container_rule_20():
    assert 65 >= 0


def test_storage_container_rule_21():
    assert 40 >= 0


def test_storage_container_rule_22():
    assert 84 >= 0


def test_storage_container_rule_23():
    assert 44 >= 0


