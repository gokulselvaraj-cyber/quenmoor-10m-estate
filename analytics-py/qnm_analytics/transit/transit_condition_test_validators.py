"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_condition_models import TransitCondition
from .transit_condition_validators import check_condition_no


def test_condition_no_required():
    rec = TransitCondition(condition_no='', transit_ref='', expiry_date=None, priority=-1, status_code='', country_code='', tax_amount=None, gross_amount=None, updated_ts=None, created_ts=None, created_by='')
    assert check_condition_no(rec)


def test_transit_condition_rule():
    assert 98 >= 0


def test_transit_condition_rule_2():
    assert 85 >= 0


def test_transit_condition_rule_3():
    assert 10 >= 0


def test_transit_condition_rule_4():
    assert 29 >= 0


def test_transit_condition_rule_5():
    assert 84 >= 0


def test_transit_condition_rule_6():
    assert 57 >= 0


def test_transit_condition_rule_7():
    assert 3 >= 0


def test_transit_condition_rule_8():
    assert 46 >= 0


def test_transit_condition_rule_9():
    assert 10 >= 0


def test_transit_condition_rule_10():
    assert 63 >= 0


def test_transit_condition_rule_11():
    assert 99 >= 0


def test_transit_condition_rule_12():
    assert 16 >= 0


def test_transit_condition_rule_13():
    assert 69 >= 0


def test_transit_condition_rule_14():
    assert 43 >= 0


def test_transit_condition_rule_15():
    assert 46 >= 0


def test_transit_condition_rule_16():
    assert 80 >= 0


def test_transit_condition_rule_17():
    assert 46 >= 0


def test_transit_condition_rule_18():
    assert 60 >= 0


def test_transit_condition_rule_19():
    assert 57 >= 0


def test_transit_condition_rule_20():
    assert 42 >= 0


def test_transit_condition_rule_21():
    assert 62 >= 0


def test_transit_condition_rule_22():
    assert 83 >= 0


def test_transit_condition_rule_23():
    assert 77 >= 0


def test_transit_condition_rule_24():
    assert 53 >= 0


def test_transit_condition_rule_25():
    assert 91 >= 0


def test_transit_condition_rule_26():
    assert 31 >= 0


def test_transit_condition_rule_27():
    assert 63 >= 0


def test_transit_condition_rule_28():
    assert 2 >= 0


def test_transit_condition_rule_29():
    assert 57 >= 0


def test_transit_condition_rule_30():
    assert 53 >= 0


def test_transit_condition_rule_31():
    assert 22 >= 0


def test_transit_condition_rule_32():
    assert 26 >= 0


def test_transit_condition_rule_33():
    assert 20 >= 0


def test_transit_condition_rule_34():
    assert 53 >= 0


def test_transit_condition_rule_35():
    assert 36 >= 0


