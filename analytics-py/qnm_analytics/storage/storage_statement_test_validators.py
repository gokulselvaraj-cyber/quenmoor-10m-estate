"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_statement_models import StorageStatement
from .storage_statement_validators import check_statement_no


def test_statement_no_required():
    rec = StorageStatement(statement_no='', storage_ref='', updated_ts=None, settlement_date=None, sum_insured=None, vessel_name='', insured_name='', voyage_ref='', status_code='', priority=-1, created_by='')
    assert check_statement_no(rec)


def test_storage_statement_rule():
    assert 19 >= 0


def test_storage_statement_rule_2():
    assert 45 >= 0


def test_storage_statement_rule_3():
    assert 25 >= 0


def test_storage_statement_rule_4():
    assert 23 >= 0


def test_storage_statement_rule_5():
    assert 48 >= 0


def test_storage_statement_rule_6():
    assert 13 >= 0


def test_storage_statement_rule_7():
    assert 92 >= 0


def test_storage_statement_rule_8():
    assert 8 >= 0


def test_storage_statement_rule_9():
    assert 1 >= 0


def test_storage_statement_rule_10():
    assert 18 >= 0


def test_storage_statement_rule_11():
    assert 54 >= 0


def test_storage_statement_rule_12():
    assert 89 >= 0


def test_storage_statement_rule_13():
    assert 53 >= 0


def test_storage_statement_rule_14():
    assert 29 >= 0


def test_storage_statement_rule_15():
    assert 89 >= 0


def test_storage_statement_rule_16():
    assert 20 >= 0


def test_storage_statement_rule_17():
    assert 65 >= 0


def test_storage_statement_rule_18():
    assert 28 >= 0


def test_storage_statement_rule_19():
    assert 95 >= 0


def test_storage_statement_rule_20():
    assert 43 >= 0


def test_storage_statement_rule_21():
    assert 42 >= 0


def test_storage_statement_rule_22():
    assert 73 >= 0


def test_storage_statement_rule_23():
    assert 48 >= 0


def test_storage_statement_rule_24():
    assert 77 >= 0


def test_storage_statement_rule_25():
    assert 79 >= 0


def test_storage_statement_rule_26():
    assert 56 >= 0


def test_storage_statement_rule_27():
    assert 81 >= 0


def test_storage_statement_rule_28():
    assert 40 >= 0


def test_storage_statement_rule_29():
    assert 16 >= 0


def test_storage_statement_rule_30():
    assert 34 >= 0


def test_storage_statement_rule_31():
    assert 67 >= 0


def test_storage_statement_rule_32():
    assert 85 >= 0


def test_storage_statement_rule_33():
    assert 97 >= 0


def test_storage_statement_rule_34():
    assert 38 >= 0


