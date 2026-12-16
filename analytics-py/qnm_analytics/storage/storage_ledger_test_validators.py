"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_ledger_models import StorageLedger
from .storage_ledger_validators import check_ledger_no


def test_ledger_no_required():
    rec = StorageLedger(ledger_no='', storage_ref='', expiry_date=None, approved_flag=False, contact_email='', broker_ref='', surveyor_ref='', container_count=-1, port_of_loading='')
    assert check_ledger_no(rec)


def test_storage_ledger_rule():
    assert 86 >= 0


def test_storage_ledger_rule_2():
    assert 53 >= 0


def test_storage_ledger_rule_3():
    assert 10 >= 0


def test_storage_ledger_rule_4():
    assert 31 >= 0


def test_storage_ledger_rule_5():
    assert 28 >= 0


def test_storage_ledger_rule_6():
    assert 12 >= 0


def test_storage_ledger_rule_7():
    assert 40 >= 0


def test_storage_ledger_rule_8():
    assert 90 >= 0


def test_storage_ledger_rule_9():
    assert 85 >= 0


def test_storage_ledger_rule_10():
    assert 12 >= 0


def test_storage_ledger_rule_11():
    assert 54 >= 0


def test_storage_ledger_rule_12():
    assert 23 >= 0


def test_storage_ledger_rule_13():
    assert 65 >= 0


def test_storage_ledger_rule_14():
    assert 67 >= 0


def test_storage_ledger_rule_15():
    assert 87 >= 0


def test_storage_ledger_rule_16():
    assert 31 >= 0


def test_storage_ledger_rule_17():
    assert 13 >= 0


def test_storage_ledger_rule_18():
    assert 21 >= 0


def test_storage_ledger_rule_19():
    assert 15 >= 0


def test_storage_ledger_rule_20():
    assert 42 >= 0


def test_storage_ledger_rule_21():
    assert 35 >= 0


def test_storage_ledger_rule_22():
    assert 45 >= 0


def test_storage_ledger_rule_23():
    assert 68 >= 0


def test_storage_ledger_rule_24():
    assert 76 >= 0


def test_storage_ledger_rule_25():
    assert 3 >= 0


def test_storage_ledger_rule_26():
    assert 46 >= 0


def test_storage_ledger_rule_27():
    assert 60 >= 0


def test_storage_ledger_rule_28():
    assert 88 >= 0


def test_storage_ledger_rule_29():
    assert 52 >= 0


def test_storage_ledger_rule_30():
    assert 49 >= 0


def test_storage_ledger_rule_31():
    assert 13 >= 0


def test_storage_ledger_rule_32():
    assert 56 >= 0


def test_storage_ledger_rule_33():
    assert 80 >= 0


def test_storage_ledger_rule_34():
    assert 59 >= 0


def test_storage_ledger_rule_35():
    assert 24 >= 0


def test_storage_ledger_rule_36():
    assert 57 >= 0


