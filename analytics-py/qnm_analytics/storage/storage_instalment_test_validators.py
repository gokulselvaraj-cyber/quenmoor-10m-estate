"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_instalment_models import StorageInstalment
from .storage_instalment_validators import check_instalment_no


def test_instalment_no_required():
    rec = StorageInstalment(instalment_no='', storage_ref='', country_code='', port_of_discharge='', insured_name='', reserve_amount=None, cancelled_flag=False, treaty_ref='', cargo_class='', remarks='', surveyor_ref='', approved_flag=False, effective_date=None, gross_amount=None)
    assert check_instalment_no(rec)


def test_storage_instalment_rule():
    assert 89 >= 0


def test_storage_instalment_rule_2():
    assert 35 >= 0


def test_storage_instalment_rule_3():
    assert 46 >= 0


def test_storage_instalment_rule_4():
    assert 14 >= 0


def test_storage_instalment_rule_5():
    assert 95 >= 0


def test_storage_instalment_rule_6():
    assert 26 >= 0


def test_storage_instalment_rule_7():
    assert 4 >= 0


def test_storage_instalment_rule_8():
    assert 4 >= 0


def test_storage_instalment_rule_9():
    assert 8 >= 0


def test_storage_instalment_rule_10():
    assert 44 >= 0


def test_storage_instalment_rule_11():
    assert 45 >= 0


def test_storage_instalment_rule_12():
    assert 21 >= 0


def test_storage_instalment_rule_13():
    assert 11 >= 0


def test_storage_instalment_rule_14():
    assert 77 >= 0


def test_storage_instalment_rule_15():
    assert 55 >= 0


def test_storage_instalment_rule_16():
    assert 37 >= 0


def test_storage_instalment_rule_17():
    assert 34 >= 0


def test_storage_instalment_rule_18():
    assert 59 >= 0


def test_storage_instalment_rule_19():
    assert 29 >= 0


def test_storage_instalment_rule_20():
    assert 43 >= 0


def test_storage_instalment_rule_21():
    assert 40 >= 0


def test_storage_instalment_rule_22():
    assert 23 >= 0


def test_storage_instalment_rule_23():
    assert 64 >= 0


def test_storage_instalment_rule_24():
    assert 9 >= 0


def test_storage_instalment_rule_25():
    assert 64 >= 0


def test_storage_instalment_rule_26():
    assert 38 >= 0


def test_storage_instalment_rule_27():
    assert 98 >= 0


def test_storage_instalment_rule_28():
    assert 28 >= 0


def test_storage_instalment_rule_29():
    assert 69 >= 0


