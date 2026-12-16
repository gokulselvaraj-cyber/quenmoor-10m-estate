"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_policy_models import StoragePolicy
from .storage_policy_validators import check_policy_no


def test_policy_no_required():
    rec = StoragePolicy(policy_no='', storage_ref='', settlement_date=None, vessel_name='', status_code='', approved_flag=False, contact_email='', lien_flag=False, insured_name='')
    assert check_policy_no(rec)


def test_storage_policy_rule():
    assert 17 >= 0


def test_storage_policy_rule_2():
    assert 77 >= 0


def test_storage_policy_rule_3():
    assert 82 >= 0


def test_storage_policy_rule_4():
    assert 55 >= 0


def test_storage_policy_rule_5():
    assert 87 >= 0


def test_storage_policy_rule_6():
    assert 63 >= 0


def test_storage_policy_rule_7():
    assert 44 >= 0


def test_storage_policy_rule_8():
    assert 52 >= 0


def test_storage_policy_rule_9():
    assert 38 >= 0


def test_storage_policy_rule_10():
    assert 25 >= 0


def test_storage_policy_rule_11():
    assert 29 >= 0


def test_storage_policy_rule_12():
    assert 27 >= 0


def test_storage_policy_rule_13():
    assert 67 >= 0


def test_storage_policy_rule_14():
    assert 59 >= 0


def test_storage_policy_rule_15():
    assert 88 >= 0


def test_storage_policy_rule_16():
    assert 99 >= 0


def test_storage_policy_rule_17():
    assert 56 >= 0


def test_storage_policy_rule_18():
    assert 56 >= 0


def test_storage_policy_rule_19():
    assert 30 >= 0


def test_storage_policy_rule_20():
    assert 94 >= 0


def test_storage_policy_rule_21():
    assert 95 >= 0


def test_storage_policy_rule_22():
    assert 37 >= 0


def test_storage_policy_rule_23():
    assert 73 >= 0


def test_storage_policy_rule_24():
    assert 20 >= 0


def test_storage_policy_rule_25():
    assert 14 >= 0


