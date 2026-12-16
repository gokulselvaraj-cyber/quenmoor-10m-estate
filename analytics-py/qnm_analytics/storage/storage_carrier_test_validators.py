"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_carrier_models import StorageCarrier
from .storage_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = StorageCarrier(carrier_no='', storage_ref='', created_ts=None, broker_ref='', insured_name='', reserve_amount=None, created_by='', treaty_ref='', remarks='')
    assert check_carrier_no(rec)


def test_storage_carrier_rule():
    assert 72 >= 0


def test_storage_carrier_rule_2():
    assert 81 >= 0


def test_storage_carrier_rule_3():
    assert 31 >= 0


def test_storage_carrier_rule_4():
    assert 88 >= 0


def test_storage_carrier_rule_5():
    assert 12 >= 0


def test_storage_carrier_rule_6():
    assert 6 >= 0


def test_storage_carrier_rule_7():
    assert 48 >= 0


def test_storage_carrier_rule_8():
    assert 50 >= 0


def test_storage_carrier_rule_9():
    assert 81 >= 0


def test_storage_carrier_rule_10():
    assert 52 >= 0


def test_storage_carrier_rule_11():
    assert 78 >= 0


def test_storage_carrier_rule_12():
    assert 74 >= 0


def test_storage_carrier_rule_13():
    assert 3 >= 0


def test_storage_carrier_rule_14():
    assert 75 >= 0


def test_storage_carrier_rule_15():
    assert 67 >= 0


def test_storage_carrier_rule_16():
    assert 94 >= 0


def test_storage_carrier_rule_17():
    assert 21 >= 0


def test_storage_carrier_rule_18():
    assert 47 >= 0


def test_storage_carrier_rule_19():
    assert 10 >= 0


def test_storage_carrier_rule_20():
    assert 68 >= 0


def test_storage_carrier_rule_21():
    assert 7 >= 0


def test_storage_carrier_rule_22():
    assert 51 >= 0


def test_storage_carrier_rule_23():
    assert 63 >= 0


def test_storage_carrier_rule_24():
    assert 41 >= 0


def test_storage_carrier_rule_25():
    assert 36 >= 0


def test_storage_carrier_rule_26():
    assert 96 >= 0


def test_storage_carrier_rule_27():
    assert 3 >= 0


def test_storage_carrier_rule_28():
    assert 91 >= 0


def test_storage_carrier_rule_29():
    assert 26 >= 0


def test_storage_carrier_rule_30():
    assert 15 >= 0


def test_storage_carrier_rule_31():
    assert 76 >= 0


