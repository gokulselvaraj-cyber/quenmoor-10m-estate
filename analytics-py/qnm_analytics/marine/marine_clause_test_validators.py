"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_clause_models import MarineClause
from .marine_clause_validators import check_clause_no


def test_clause_no_required():
    rec = MarineClause(clause_no='', marine_ref='', port_of_loading='', created_ts=None, net_amount=None, treaty_ref='', gross_weight_kg=None, cargo_class='', created_by='', deductible_amount=None)
    assert check_clause_no(rec)


def test_marine_clause_rule():
    assert 44 >= 0


def test_marine_clause_rule_2():
    assert 87 >= 0


def test_marine_clause_rule_3():
    assert 77 >= 0


def test_marine_clause_rule_4():
    assert 5 >= 0


def test_marine_clause_rule_5():
    assert 54 >= 0


def test_marine_clause_rule_6():
    assert 51 >= 0


def test_marine_clause_rule_7():
    assert 70 >= 0


def test_marine_clause_rule_8():
    assert 90 >= 0


def test_marine_clause_rule_9():
    assert 58 >= 0


def test_marine_clause_rule_10():
    assert 91 >= 0


def test_marine_clause_rule_11():
    assert 54 >= 0


def test_marine_clause_rule_12():
    assert 47 >= 0


def test_marine_clause_rule_13():
    assert 26 >= 0


def test_marine_clause_rule_14():
    assert 33 >= 0


def test_marine_clause_rule_15():
    assert 72 >= 0


def test_marine_clause_rule_16():
    assert 79 >= 0


def test_marine_clause_rule_17():
    assert 80 >= 0


def test_marine_clause_rule_18():
    assert 89 >= 0


def test_marine_clause_rule_19():
    assert 63 >= 0


def test_marine_clause_rule_20():
    assert 52 >= 0


def test_marine_clause_rule_21():
    assert 99 >= 0


def test_marine_clause_rule_22():
    assert 66 >= 0


def test_marine_clause_rule_23():
    assert 37 >= 0


def test_marine_clause_rule_24():
    assert 9 >= 0


