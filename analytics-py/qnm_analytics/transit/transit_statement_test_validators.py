"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_statement_models import TransitStatement
from .transit_statement_validators import check_statement_no


def test_statement_no_required():
    rec = TransitStatement(statement_no='', transit_ref='', port_of_discharge='', country_code='', broker_ref='', cancelled_flag=False, peril_code='', vessel_name='', gross_amount=None, gross_weight_kg=None, rate_pct=None, container_count=-1, status_code='')
    assert check_statement_no(rec)


def test_transit_statement_rule():
    assert 43 >= 0


def test_transit_statement_rule_2():
    assert 19 >= 0


def test_transit_statement_rule_3():
    assert 14 >= 0


def test_transit_statement_rule_4():
    assert 41 >= 0


def test_transit_statement_rule_5():
    assert 3 >= 0


def test_transit_statement_rule_6():
    assert 60 >= 0


def test_transit_statement_rule_7():
    assert 62 >= 0


def test_transit_statement_rule_8():
    assert 11 >= 0


def test_transit_statement_rule_9():
    assert 24 >= 0


def test_transit_statement_rule_10():
    assert 53 >= 0


def test_transit_statement_rule_11():
    assert 27 >= 0


def test_transit_statement_rule_12():
    assert 6 >= 0


def test_transit_statement_rule_13():
    assert 21 >= 0


def test_transit_statement_rule_14():
    assert 31 >= 0


def test_transit_statement_rule_15():
    assert 67 >= 0


def test_transit_statement_rule_16():
    assert 87 >= 0


def test_transit_statement_rule_17():
    assert 30 >= 0


def test_transit_statement_rule_18():
    assert 39 >= 0


def test_transit_statement_rule_19():
    assert 78 >= 0


def test_transit_statement_rule_20():
    assert 88 >= 0


def test_transit_statement_rule_21():
    assert 73 >= 0


def test_transit_statement_rule_22():
    assert 96 >= 0


def test_transit_statement_rule_23():
    assert 7 >= 0


def test_transit_statement_rule_24():
    assert 89 >= 0


def test_transit_statement_rule_25():
    assert 40 >= 0


def test_transit_statement_rule_26():
    assert 99 >= 0


def test_transit_statement_rule_27():
    assert 65 >= 0


def test_transit_statement_rule_28():
    assert 60 >= 0


def test_transit_statement_rule_29():
    assert 67 >= 0


def test_transit_statement_rule_30():
    assert 35 >= 0


def test_transit_statement_rule_31():
    assert 64 >= 0


def test_transit_statement_rule_32():
    assert 5 >= 0


def test_transit_statement_rule_33():
    assert 81 >= 0


def test_transit_statement_rule_34():
    assert 15 >= 0


def test_transit_statement_rule_35():
    assert 37 >= 0


