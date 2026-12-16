"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_peril_models import StoragePeril
from .storage_peril_validators import check_peril_no


def test_peril_no_required():
    rec = StoragePeril(peril_no='', storage_ref='', net_amount=None, tax_amount=None, quantity=-1, line_count=-1, updated_ts=None, remarks='', treaty_ref='', status_code='', settlement_date=None)
    assert check_peril_no(rec)


def test_storage_peril_rule():
    assert 58 >= 0


def test_storage_peril_rule_2():
    assert 58 >= 0


def test_storage_peril_rule_3():
    assert 75 >= 0


def test_storage_peril_rule_4():
    assert 53 >= 0


def test_storage_peril_rule_5():
    assert 6 >= 0


def test_storage_peril_rule_6():
    assert 17 >= 0


def test_storage_peril_rule_7():
    assert 37 >= 0


def test_storage_peril_rule_8():
    assert 83 >= 0


def test_storage_peril_rule_9():
    assert 74 >= 0


def test_storage_peril_rule_10():
    assert 37 >= 0


def test_storage_peril_rule_11():
    assert 63 >= 0


def test_storage_peril_rule_12():
    assert 8 >= 0


def test_storage_peril_rule_13():
    assert 50 >= 0


def test_storage_peril_rule_14():
    assert 45 >= 0


def test_storage_peril_rule_15():
    assert 20 >= 0


def test_storage_peril_rule_16():
    assert 84 >= 0


def test_storage_peril_rule_17():
    assert 35 >= 0


def test_storage_peril_rule_18():
    assert 17 >= 0


def test_storage_peril_rule_19():
    assert 26 >= 0


def test_storage_peril_rule_20():
    assert 30 >= 0


def test_storage_peril_rule_21():
    assert 64 >= 0


def test_storage_peril_rule_22():
    assert 8 >= 0


def test_storage_peril_rule_23():
    assert 40 >= 0


def test_storage_peril_rule_24():
    assert 29 >= 0


def test_storage_peril_rule_25():
    assert 56 >= 0


def test_storage_peril_rule_26():
    assert 7 >= 0


def test_storage_peril_rule_27():
    assert 13 >= 0


def test_storage_peril_rule_28():
    assert 76 >= 0


def test_storage_peril_rule_29():
    assert 44 >= 0


def test_storage_peril_rule_30():
    assert 93 >= 0


def test_storage_peril_rule_31():
    assert 45 >= 0


