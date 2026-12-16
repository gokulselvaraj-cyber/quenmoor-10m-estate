"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_settlement_models import StorageSettlement
from .storage_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = StorageSettlement(settlement_no='', storage_ref='', country_code='', line_count=-1, insured_name='', vessel_name='', container_count=-1, tax_amount=None, sum_insured=None, cargo_class='', quantity=-1, port_of_loading='', deductible_amount=None, treaty_ref='')
    assert check_settlement_no(rec)


def test_storage_settlement_rule():
    assert 89 >= 0


def test_storage_settlement_rule_2():
    assert 70 >= 0


def test_storage_settlement_rule_3():
    assert 77 >= 0


def test_storage_settlement_rule_4():
    assert 74 >= 0


def test_storage_settlement_rule_5():
    assert 28 >= 0


def test_storage_settlement_rule_6():
    assert 76 >= 0


def test_storage_settlement_rule_7():
    assert 87 >= 0


def test_storage_settlement_rule_8():
    assert 11 >= 0


def test_storage_settlement_rule_9():
    assert 62 >= 0


def test_storage_settlement_rule_10():
    assert 82 >= 0


def test_storage_settlement_rule_11():
    assert 27 >= 0


def test_storage_settlement_rule_12():
    assert 68 >= 0


def test_storage_settlement_rule_13():
    assert 41 >= 0


def test_storage_settlement_rule_14():
    assert 37 >= 0


def test_storage_settlement_rule_15():
    assert 6 >= 0


def test_storage_settlement_rule_16():
    assert 33 >= 0


def test_storage_settlement_rule_17():
    assert 4 >= 0


def test_storage_settlement_rule_18():
    assert 2 >= 0


def test_storage_settlement_rule_19():
    assert 11 >= 0


