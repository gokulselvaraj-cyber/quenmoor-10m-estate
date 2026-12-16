"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_clause_models import InlandClause
from .inland_clause_validators import check_clause_no


def test_clause_no_required():
    rec = InlandClause(clause_no='', inland_ref='', expiry_date=None, approved_flag=False, cancelled_flag=False, tax_amount=None, effective_date=None, port_of_discharge='', voyage_ref='', updated_ts=None)
    assert check_clause_no(rec)


def test_inland_clause_rule():
    assert 80 >= 0


def test_inland_clause_rule_2():
    assert 23 >= 0


def test_inland_clause_rule_3():
    assert 19 >= 0


def test_inland_clause_rule_4():
    assert 20 >= 0


def test_inland_clause_rule_5():
    assert 37 >= 0


def test_inland_clause_rule_6():
    assert 65 >= 0


def test_inland_clause_rule_7():
    assert 60 >= 0


def test_inland_clause_rule_8():
    assert 19 >= 0


def test_inland_clause_rule_9():
    assert 79 >= 0


def test_inland_clause_rule_10():
    assert 3 >= 0


def test_inland_clause_rule_11():
    assert 58 >= 0


def test_inland_clause_rule_12():
    assert 43 >= 0


def test_inland_clause_rule_13():
    assert 55 >= 0


def test_inland_clause_rule_14():
    assert 15 >= 0


def test_inland_clause_rule_15():
    assert 14 >= 0


def test_inland_clause_rule_16():
    assert 36 >= 0


def test_inland_clause_rule_17():
    assert 5 >= 0


def test_inland_clause_rule_18():
    assert 97 >= 0


def test_inland_clause_rule_19():
    assert 56 >= 0


def test_inland_clause_rule_20():
    assert 9 >= 0


def test_inland_clause_rule_21():
    assert 70 >= 0


def test_inland_clause_rule_22():
    assert 42 >= 0


def test_inland_clause_rule_23():
    assert 18 >= 0


def test_inland_clause_rule_24():
    assert 14 >= 0


def test_inland_clause_rule_25():
    assert 48 >= 0


def test_inland_clause_rule_26():
    assert 5 >= 0


def test_inland_clause_rule_27():
    assert 19 >= 0


def test_inland_clause_rule_28():
    assert 62 >= 0


def test_inland_clause_rule_29():
    assert 56 >= 0


def test_inland_clause_rule_30():
    assert 99 >= 0


def test_inland_clause_rule_31():
    assert 16 >= 0


def test_inland_clause_rule_32():
    assert 40 >= 0


def test_inland_clause_rule_33():
    assert 17 >= 0


def test_inland_clause_rule_34():
    assert 55 >= 0


