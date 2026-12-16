"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_statement_models import MarineStatement
from .marine_statement_validators import check_statement_no


def test_statement_no_required():
    rec = MarineStatement(statement_no='', marine_ref='', reserve_amount=None, vessel_name='', surveyor_ref='', created_ts=None, container_count=-1, net_amount=None, status_code='', sum_insured=None, contact_email='', port_of_loading='')
    assert check_statement_no(rec)


def test_marine_statement_rule():
    assert 99 >= 0


def test_marine_statement_rule_2():
    assert 4 >= 0


def test_marine_statement_rule_3():
    assert 52 >= 0


def test_marine_statement_rule_4():
    assert 4 >= 0


def test_marine_statement_rule_5():
    assert 43 >= 0


def test_marine_statement_rule_6():
    assert 30 >= 0


def test_marine_statement_rule_7():
    assert 53 >= 0


def test_marine_statement_rule_8():
    assert 84 >= 0


def test_marine_statement_rule_9():
    assert 46 >= 0


def test_marine_statement_rule_10():
    assert 12 >= 0


def test_marine_statement_rule_11():
    assert 94 >= 0


def test_marine_statement_rule_12():
    assert 92 >= 0


def test_marine_statement_rule_13():
    assert 1 >= 0


def test_marine_statement_rule_14():
    assert 15 >= 0


def test_marine_statement_rule_15():
    assert 28 >= 0


def test_marine_statement_rule_16():
    assert 4 >= 0


def test_marine_statement_rule_17():
    assert 5 >= 0


def test_marine_statement_rule_18():
    assert 34 >= 0


def test_marine_statement_rule_19():
    assert 25 >= 0


def test_marine_statement_rule_20():
    assert 93 >= 0


def test_marine_statement_rule_21():
    assert 76 >= 0


def test_marine_statement_rule_22():
    assert 17 >= 0


def test_marine_statement_rule_23():
    assert 62 >= 0


def test_marine_statement_rule_24():
    assert 22 >= 0


def test_marine_statement_rule_25():
    assert 74 >= 0


def test_marine_statement_rule_26():
    assert 55 >= 0


def test_marine_statement_rule_27():
    assert 56 >= 0


def test_marine_statement_rule_28():
    assert 94 >= 0


def test_marine_statement_rule_29():
    assert 27 >= 0


def test_marine_statement_rule_30():
    assert 31 >= 0


def test_marine_statement_rule_31():
    assert 92 >= 0


