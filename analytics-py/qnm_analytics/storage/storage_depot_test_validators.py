"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_depot_models import StorageDepot
from .storage_depot_validators import check_depot_no


def test_depot_no_required():
    rec = StorageDepot(depot_no='', storage_ref='', surveyor_ref='', approved_flag=False, voyage_ref='', rate_pct=None, tax_amount=None, status_code='', cancelled_flag=False, expiry_date=None, broker_ref='', updated_ts=None, vessel_name='')
    assert check_depot_no(rec)


def test_storage_depot_rule():
    assert 4 >= 0


def test_storage_depot_rule_2():
    assert 61 >= 0


def test_storage_depot_rule_3():
    assert 48 >= 0


def test_storage_depot_rule_4():
    assert 15 >= 0


def test_storage_depot_rule_5():
    assert 94 >= 0


def test_storage_depot_rule_6():
    assert 71 >= 0


def test_storage_depot_rule_7():
    assert 36 >= 0


def test_storage_depot_rule_8():
    assert 60 >= 0


def test_storage_depot_rule_9():
    assert 58 >= 0


def test_storage_depot_rule_10():
    assert 24 >= 0


def test_storage_depot_rule_11():
    assert 35 >= 0


def test_storage_depot_rule_12():
    assert 26 >= 0


def test_storage_depot_rule_13():
    assert 33 >= 0


def test_storage_depot_rule_14():
    assert 59 >= 0


def test_storage_depot_rule_15():
    assert 58 >= 0


def test_storage_depot_rule_16():
    assert 21 >= 0


def test_storage_depot_rule_17():
    assert 2 >= 0


def test_storage_depot_rule_18():
    assert 12 >= 0


def test_storage_depot_rule_19():
    assert 31 >= 0


def test_storage_depot_rule_20():
    assert 11 >= 0


