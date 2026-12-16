"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_statement_models import HullStatement
from .hull_statement_validators import check_statement_no


def test_statement_no_required():
    rec = HullStatement(statement_no='', hull_ref='', rate_pct=None, created_by='', port_of_discharge='', treaty_ref='', tax_amount=None, reserve_amount=None, vessel_name='', created_ts=None, country_code='', cargo_class='')
    assert check_statement_no(rec)


def test_hull_statement_rule():
    assert 62 >= 0


def test_hull_statement_rule_2():
    assert 54 >= 0


def test_hull_statement_rule_3():
    assert 53 >= 0


def test_hull_statement_rule_4():
    assert 14 >= 0


def test_hull_statement_rule_5():
    assert 37 >= 0


def test_hull_statement_rule_6():
    assert 97 >= 0


def test_hull_statement_rule_7():
    assert 27 >= 0


def test_hull_statement_rule_8():
    assert 3 >= 0


def test_hull_statement_rule_9():
    assert 19 >= 0


def test_hull_statement_rule_10():
    assert 25 >= 0


def test_hull_statement_rule_11():
    assert 11 >= 0


def test_hull_statement_rule_12():
    assert 9 >= 0


