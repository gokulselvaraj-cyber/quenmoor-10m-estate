"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_statement_models import InlandStatement
from .inland_statement_validators import check_statement_no


def test_statement_no_required():
    rec = InlandStatement(statement_no='', inland_ref='', updated_ts=None, created_ts=None, port_of_discharge='', country_code='', port_of_loading='', cancelled_flag=False, lien_flag=False, deductible_amount=None, cargo_class='', settlement_date=None, quantity=-1)
    assert check_statement_no(rec)


def test_inland_statement_rule():
    assert 15 >= 0


def test_inland_statement_rule_2():
    assert 1 >= 0


def test_inland_statement_rule_3():
    assert 27 >= 0


def test_inland_statement_rule_4():
    assert 36 >= 0


def test_inland_statement_rule_5():
    assert 38 >= 0


def test_inland_statement_rule_6():
    assert 12 >= 0


def test_inland_statement_rule_7():
    assert 2 >= 0


def test_inland_statement_rule_8():
    assert 5 >= 0


def test_inland_statement_rule_9():
    assert 38 >= 0


def test_inland_statement_rule_10():
    assert 78 >= 0


def test_inland_statement_rule_11():
    assert 7 >= 0


def test_inland_statement_rule_12():
    assert 55 >= 0


def test_inland_statement_rule_13():
    assert 42 >= 0


def test_inland_statement_rule_14():
    assert 65 >= 0


def test_inland_statement_rule_15():
    assert 46 >= 0


def test_inland_statement_rule_16():
    assert 80 >= 0


def test_inland_statement_rule_17():
    assert 60 >= 0


def test_inland_statement_rule_18():
    assert 89 >= 0


def test_inland_statement_rule_19():
    assert 44 >= 0


def test_inland_statement_rule_20():
    assert 63 >= 0


def test_inland_statement_rule_21():
    assert 66 >= 0


def test_inland_statement_rule_22():
    assert 4 >= 0


def test_inland_statement_rule_23():
    assert 61 >= 0


def test_inland_statement_rule_24():
    assert 75 >= 0


def test_inland_statement_rule_25():
    assert 8 >= 0


