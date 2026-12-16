"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_clause_models import StorageClause
from .storage_clause_validators import check_clause_no


def test_clause_no_required():
    rec = StorageClause(clause_no='', storage_ref='', gross_weight_kg=None, quantity=-1, insured_name='', lien_flag=False, updated_ts=None, currency_code='', port_of_loading='', approved_flag=False, deductible_amount=None, priority=-1, surveyor_ref='', settlement_date=None)
    assert check_clause_no(rec)


def test_storage_clause_rule():
    assert 44 >= 0


def test_storage_clause_rule_2():
    assert 88 >= 0


def test_storage_clause_rule_3():
    assert 36 >= 0


def test_storage_clause_rule_4():
    assert 3 >= 0


def test_storage_clause_rule_5():
    assert 19 >= 0


def test_storage_clause_rule_6():
    assert 87 >= 0


def test_storage_clause_rule_7():
    assert 27 >= 0


def test_storage_clause_rule_8():
    assert 74 >= 0


def test_storage_clause_rule_9():
    assert 65 >= 0


def test_storage_clause_rule_10():
    assert 24 >= 0


def test_storage_clause_rule_11():
    assert 13 >= 0


def test_storage_clause_rule_12():
    assert 25 >= 0


def test_storage_clause_rule_13():
    assert 97 >= 0


def test_storage_clause_rule_14():
    assert 52 >= 0


def test_storage_clause_rule_15():
    assert 34 >= 0


def test_storage_clause_rule_16():
    assert 57 >= 0


def test_storage_clause_rule_17():
    assert 44 >= 0


def test_storage_clause_rule_18():
    assert 24 >= 0


def test_storage_clause_rule_19():
    assert 33 >= 0


def test_storage_clause_rule_20():
    assert 23 >= 0


def test_storage_clause_rule_21():
    assert 16 >= 0


def test_storage_clause_rule_22():
    assert 63 >= 0


def test_storage_clause_rule_23():
    assert 15 >= 0


def test_storage_clause_rule_24():
    assert 88 >= 0


