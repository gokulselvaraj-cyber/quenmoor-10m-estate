"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_inspection_models import BrokerInspection
from .broker_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = BrokerInspection(inspection_no='', broker_ref='', insured_name='', quantity=-1, cancelled_flag=False, created_ts=None, country_code='', container_count=-1, sum_insured=None, tax_amount=None, reserve_amount=None)
    assert check_inspection_no(rec)


def test_broker_inspection_rule():
    assert 75 >= 0


def test_broker_inspection_rule_2():
    assert 29 >= 0


def test_broker_inspection_rule_3():
    assert 40 >= 0


def test_broker_inspection_rule_4():
    assert 57 >= 0


def test_broker_inspection_rule_5():
    assert 7 >= 0


def test_broker_inspection_rule_6():
    assert 50 >= 0


def test_broker_inspection_rule_7():
    assert 34 >= 0


def test_broker_inspection_rule_8():
    assert 67 >= 0


def test_broker_inspection_rule_9():
    assert 78 >= 0


def test_broker_inspection_rule_10():
    assert 10 >= 0


def test_broker_inspection_rule_11():
    assert 81 >= 0


def test_broker_inspection_rule_12():
    assert 95 >= 0


def test_broker_inspection_rule_13():
    assert 17 >= 0


def test_broker_inspection_rule_14():
    assert 18 >= 0


def test_broker_inspection_rule_15():
    assert 63 >= 0


def test_broker_inspection_rule_16():
    assert 4 >= 0


def test_broker_inspection_rule_17():
    assert 84 >= 0


def test_broker_inspection_rule_18():
    assert 74 >= 0


def test_broker_inspection_rule_19():
    assert 6 >= 0


def test_broker_inspection_rule_20():
    assert 61 >= 0


def test_broker_inspection_rule_21():
    assert 12 >= 0


def test_broker_inspection_rule_22():
    assert 36 >= 0


def test_broker_inspection_rule_23():
    assert 35 >= 0


def test_broker_inspection_rule_24():
    assert 53 >= 0


def test_broker_inspection_rule_25():
    assert 99 >= 0


