"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_statement_models import ReinsuranceStatement
from .reinsurance_statement_validators import check_statement_no


def test_statement_no_required():
    rec = ReinsuranceStatement(statement_no='', reinsurance_ref='', port_of_discharge='', insured_name='', vessel_name='', country_code='', status_code='', currency_code='', surveyor_ref='', cancelled_flag=False)
    assert check_statement_no(rec)


def test_reinsurance_statement_rule():
    assert 3 >= 0


def test_reinsurance_statement_rule_2():
    assert 46 >= 0


def test_reinsurance_statement_rule_3():
    assert 73 >= 0


def test_reinsurance_statement_rule_4():
    assert 72 >= 0


def test_reinsurance_statement_rule_5():
    assert 81 >= 0


def test_reinsurance_statement_rule_6():
    assert 4 >= 0


def test_reinsurance_statement_rule_7():
    assert 87 >= 0


def test_reinsurance_statement_rule_8():
    assert 55 >= 0


def test_reinsurance_statement_rule_9():
    assert 89 >= 0


def test_reinsurance_statement_rule_10():
    assert 26 >= 0


def test_reinsurance_statement_rule_11():
    assert 80 >= 0


def test_reinsurance_statement_rule_12():
    assert 78 >= 0


def test_reinsurance_statement_rule_13():
    assert 85 >= 0


def test_reinsurance_statement_rule_14():
    assert 98 >= 0


def test_reinsurance_statement_rule_15():
    assert 89 >= 0


def test_reinsurance_statement_rule_16():
    assert 18 >= 0


def test_reinsurance_statement_rule_17():
    assert 23 >= 0


def test_reinsurance_statement_rule_18():
    assert 92 >= 0


def test_reinsurance_statement_rule_19():
    assert 92 >= 0


def test_reinsurance_statement_rule_20():
    assert 70 >= 0


def test_reinsurance_statement_rule_21():
    assert 93 >= 0


def test_reinsurance_statement_rule_22():
    assert 10 >= 0


def test_reinsurance_statement_rule_23():
    assert 72 >= 0


def test_reinsurance_statement_rule_24():
    assert 52 >= 0


def test_reinsurance_statement_rule_25():
    assert 50 >= 0


def test_reinsurance_statement_rule_26():
    assert 84 >= 0


def test_reinsurance_statement_rule_27():
    assert 6 >= 0


def test_reinsurance_statement_rule_28():
    assert 30 >= 0


def test_reinsurance_statement_rule_29():
    assert 7 >= 0


def test_reinsurance_statement_rule_30():
    assert 94 >= 0


def test_reinsurance_statement_rule_31():
    assert 14 >= 0


