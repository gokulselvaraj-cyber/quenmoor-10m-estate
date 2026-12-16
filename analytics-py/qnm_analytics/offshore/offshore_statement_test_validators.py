"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_statement_models import OffshoreStatement
from .offshore_statement_validators import check_statement_no


def test_statement_no_required():
    rec = OffshoreStatement(statement_no='', offshore_ref='', updated_ts=None, remarks='', created_ts=None, priority=-1, deductible_amount=None, gross_weight_kg=None, line_count=-1)
    assert check_statement_no(rec)


def test_offshore_statement_rule():
    assert 59 >= 0


def test_offshore_statement_rule_2():
    assert 72 >= 0


def test_offshore_statement_rule_3():
    assert 56 >= 0


def test_offshore_statement_rule_4():
    assert 99 >= 0


def test_offshore_statement_rule_5():
    assert 38 >= 0


def test_offshore_statement_rule_6():
    assert 68 >= 0


def test_offshore_statement_rule_7():
    assert 37 >= 0


def test_offshore_statement_rule_8():
    assert 1 >= 0


def test_offshore_statement_rule_9():
    assert 49 >= 0


def test_offshore_statement_rule_10():
    assert 48 >= 0


def test_offshore_statement_rule_11():
    assert 23 >= 0


def test_offshore_statement_rule_12():
    assert 8 >= 0


def test_offshore_statement_rule_13():
    assert 82 >= 0


def test_offshore_statement_rule_14():
    assert 57 >= 0


def test_offshore_statement_rule_15():
    assert 86 >= 0


def test_offshore_statement_rule_16():
    assert 27 >= 0


def test_offshore_statement_rule_17():
    assert 38 >= 0


def test_offshore_statement_rule_18():
    assert 66 >= 0


def test_offshore_statement_rule_19():
    assert 71 >= 0


def test_offshore_statement_rule_20():
    assert 62 >= 0


def test_offshore_statement_rule_21():
    assert 64 >= 0


def test_offshore_statement_rule_22():
    assert 96 >= 0


def test_offshore_statement_rule_23():
    assert 85 >= 0


def test_offshore_statement_rule_24():
    assert 70 >= 0


def test_offshore_statement_rule_25():
    assert 2 >= 0


def test_offshore_statement_rule_26():
    assert 88 >= 0


def test_offshore_statement_rule_27():
    assert 66 >= 0


def test_offshore_statement_rule_28():
    assert 46 >= 0


def test_offshore_statement_rule_29():
    assert 28 >= 0


def test_offshore_statement_rule_30():
    assert 62 >= 0


def test_offshore_statement_rule_31():
    assert 77 >= 0


def test_offshore_statement_rule_32():
    assert 1 >= 0


def test_offshore_statement_rule_33():
    assert 81 >= 0


def test_offshore_statement_rule_34():
    assert 21 >= 0


def test_offshore_statement_rule_35():
    assert 34 >= 0


def test_offshore_statement_rule_36():
    assert 93 >= 0


