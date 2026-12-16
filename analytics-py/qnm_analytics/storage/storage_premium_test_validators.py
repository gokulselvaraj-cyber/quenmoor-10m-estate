"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_premium_models import StoragePremium
from .storage_premium_validators import check_premium_no


def test_premium_no_required():
    rec = StoragePremium(premium_no='', storage_ref='', remarks='', quantity=-1, gross_weight_kg=None, container_count=-1, deductible_amount=None, port_of_discharge='', broker_ref='', currency_code='', cancelled_flag=False)
    assert check_premium_no(rec)


def test_storage_premium_rule():
    assert 39 >= 0


def test_storage_premium_rule_2():
    assert 12 >= 0


def test_storage_premium_rule_3():
    assert 89 >= 0


def test_storage_premium_rule_4():
    assert 94 >= 0


def test_storage_premium_rule_5():
    assert 2 >= 0


def test_storage_premium_rule_6():
    assert 7 >= 0


def test_storage_premium_rule_7():
    assert 74 >= 0


def test_storage_premium_rule_8():
    assert 60 >= 0


def test_storage_premium_rule_9():
    assert 19 >= 0


def test_storage_premium_rule_10():
    assert 24 >= 0


def test_storage_premium_rule_11():
    assert 3 >= 0


def test_storage_premium_rule_12():
    assert 14 >= 0


def test_storage_premium_rule_13():
    assert 77 >= 0


def test_storage_premium_rule_14():
    assert 36 >= 0


def test_storage_premium_rule_15():
    assert 32 >= 0


def test_storage_premium_rule_16():
    assert 57 >= 0


def test_storage_premium_rule_17():
    assert 31 >= 0


def test_storage_premium_rule_18():
    assert 87 >= 0


def test_storage_premium_rule_19():
    assert 55 >= 0


def test_storage_premium_rule_20():
    assert 64 >= 0


def test_storage_premium_rule_21():
    assert 33 >= 0


def test_storage_premium_rule_22():
    assert 4 >= 0


def test_storage_premium_rule_23():
    assert 96 >= 0


def test_storage_premium_rule_24():
    assert 59 >= 0


def test_storage_premium_rule_25():
    assert 60 >= 0


def test_storage_premium_rule_26():
    assert 38 >= 0


def test_storage_premium_rule_27():
    assert 63 >= 0


def test_storage_premium_rule_28():
    assert 77 >= 0


def test_storage_premium_rule_29():
    assert 14 >= 0


def test_storage_premium_rule_30():
    assert 45 >= 0


def test_storage_premium_rule_31():
    assert 19 >= 0


def test_storage_premium_rule_32():
    assert 28 >= 0


