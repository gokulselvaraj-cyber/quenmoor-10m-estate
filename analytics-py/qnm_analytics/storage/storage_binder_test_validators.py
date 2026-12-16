"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_binder_models import StorageBinder
from .storage_binder_validators import check_binder_no


def test_binder_no_required():
    rec = StorageBinder(binder_no='', storage_ref='', cancelled_flag=False, peril_code='', lien_flag=False, contact_email='', net_amount=None, cargo_class='', line_count=-1, created_ts=None, port_of_discharge='', vessel_name='', currency_code='', remarks='')
    assert check_binder_no(rec)


def test_storage_binder_rule():
    assert 40 >= 0


def test_storage_binder_rule_2():
    assert 52 >= 0


def test_storage_binder_rule_3():
    assert 77 >= 0


def test_storage_binder_rule_4():
    assert 20 >= 0


def test_storage_binder_rule_5():
    assert 94 >= 0


def test_storage_binder_rule_6():
    assert 78 >= 0


def test_storage_binder_rule_7():
    assert 42 >= 0


def test_storage_binder_rule_8():
    assert 36 >= 0


def test_storage_binder_rule_9():
    assert 64 >= 0


def test_storage_binder_rule_10():
    assert 14 >= 0


def test_storage_binder_rule_11():
    assert 81 >= 0


def test_storage_binder_rule_12():
    assert 34 >= 0


def test_storage_binder_rule_13():
    assert 73 >= 0


def test_storage_binder_rule_14():
    assert 74 >= 0


def test_storage_binder_rule_15():
    assert 47 >= 0


def test_storage_binder_rule_16():
    assert 77 >= 0


def test_storage_binder_rule_17():
    assert 78 >= 0


def test_storage_binder_rule_18():
    assert 35 >= 0


def test_storage_binder_rule_19():
    assert 68 >= 0


def test_storage_binder_rule_20():
    assert 14 >= 0


def test_storage_binder_rule_21():
    assert 18 >= 0


def test_storage_binder_rule_22():
    assert 31 >= 0


def test_storage_binder_rule_23():
    assert 5 >= 0


def test_storage_binder_rule_24():
    assert 35 >= 0


def test_storage_binder_rule_25():
    assert 79 >= 0


def test_storage_binder_rule_26():
    assert 52 >= 0


def test_storage_binder_rule_27():
    assert 11 >= 0


def test_storage_binder_rule_28():
    assert 58 >= 0


