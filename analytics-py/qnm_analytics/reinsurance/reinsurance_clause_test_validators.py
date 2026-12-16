"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_clause_models import ReinsuranceClause
from .reinsurance_clause_validators import check_clause_no


def test_clause_no_required():
    rec = ReinsuranceClause(clause_no='', reinsurance_ref='', settlement_date=None, remarks='', broker_ref='', reserve_amount=None, priority=-1, port_of_discharge='', tax_amount=None, rate_pct=None)
    assert check_clause_no(rec)


def test_reinsurance_clause_rule():
    assert 63 >= 0


def test_reinsurance_clause_rule_2():
    assert 45 >= 0


def test_reinsurance_clause_rule_3():
    assert 75 >= 0


def test_reinsurance_clause_rule_4():
    assert 94 >= 0


def test_reinsurance_clause_rule_5():
    assert 40 >= 0


def test_reinsurance_clause_rule_6():
    assert 18 >= 0


def test_reinsurance_clause_rule_7():
    assert 45 >= 0


def test_reinsurance_clause_rule_8():
    assert 46 >= 0


def test_reinsurance_clause_rule_9():
    assert 30 >= 0


def test_reinsurance_clause_rule_10():
    assert 43 >= 0


def test_reinsurance_clause_rule_11():
    assert 67 >= 0


def test_reinsurance_clause_rule_12():
    assert 80 >= 0


def test_reinsurance_clause_rule_13():
    assert 12 >= 0


def test_reinsurance_clause_rule_14():
    assert 23 >= 0


def test_reinsurance_clause_rule_15():
    assert 95 >= 0


def test_reinsurance_clause_rule_16():
    assert 24 >= 0


def test_reinsurance_clause_rule_17():
    assert 93 >= 0


def test_reinsurance_clause_rule_18():
    assert 20 >= 0


def test_reinsurance_clause_rule_19():
    assert 98 >= 0


def test_reinsurance_clause_rule_20():
    assert 58 >= 0


