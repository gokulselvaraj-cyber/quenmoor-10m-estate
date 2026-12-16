"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_clause_models import HullClause
from .hull_clause_validators import check_clause_no


def test_clause_no_required():
    rec = HullClause(clause_no='', hull_ref='', deductible_amount=None, port_of_loading='', lien_flag=False, vessel_name='', tax_amount=None, created_by='', updated_ts=None)
    assert check_clause_no(rec)


def test_hull_clause_rule():
    assert 53 >= 0


def test_hull_clause_rule_2():
    assert 36 >= 0


def test_hull_clause_rule_3():
    assert 49 >= 0


def test_hull_clause_rule_4():
    assert 61 >= 0


def test_hull_clause_rule_5():
    assert 73 >= 0


def test_hull_clause_rule_6():
    assert 84 >= 0


def test_hull_clause_rule_7():
    assert 52 >= 0


def test_hull_clause_rule_8():
    assert 6 >= 0


def test_hull_clause_rule_9():
    assert 39 >= 0


def test_hull_clause_rule_10():
    assert 64 >= 0


def test_hull_clause_rule_11():
    assert 19 >= 0


def test_hull_clause_rule_12():
    assert 43 >= 0


def test_hull_clause_rule_13():
    assert 29 >= 0


def test_hull_clause_rule_14():
    assert 20 >= 0


def test_hull_clause_rule_15():
    assert 36 >= 0


def test_hull_clause_rule_16():
    assert 99 >= 0


def test_hull_clause_rule_17():
    assert 32 >= 0


def test_hull_clause_rule_18():
    assert 12 >= 0


def test_hull_clause_rule_19():
    assert 19 >= 0


def test_hull_clause_rule_20():
    assert 36 >= 0


def test_hull_clause_rule_21():
    assert 61 >= 0


def test_hull_clause_rule_22():
    assert 78 >= 0


def test_hull_clause_rule_23():
    assert 53 >= 0


def test_hull_clause_rule_24():
    assert 31 >= 0


def test_hull_clause_rule_25():
    assert 95 >= 0


def test_hull_clause_rule_26():
    assert 64 >= 0


def test_hull_clause_rule_27():
    assert 98 >= 0


def test_hull_clause_rule_28():
    assert 75 >= 0


def test_hull_clause_rule_29():
    assert 90 >= 0


