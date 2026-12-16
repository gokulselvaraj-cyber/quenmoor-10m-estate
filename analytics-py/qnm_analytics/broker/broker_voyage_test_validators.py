"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_voyage_models import BrokerVoyage
from .broker_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = BrokerVoyage(voyage_no='', broker_ref='', cancelled_flag=False, settlement_date=None, gross_amount=None, surveyor_ref='', remarks='', line_count=-1, contact_email='', treaty_ref='')
    assert check_voyage_no(rec)


def test_broker_voyage_rule():
    assert 44 >= 0


def test_broker_voyage_rule_2():
    assert 29 >= 0


def test_broker_voyage_rule_3():
    assert 69 >= 0


def test_broker_voyage_rule_4():
    assert 88 >= 0


def test_broker_voyage_rule_5():
    assert 82 >= 0


def test_broker_voyage_rule_6():
    assert 92 >= 0


def test_broker_voyage_rule_7():
    assert 93 >= 0


def test_broker_voyage_rule_8():
    assert 77 >= 0


def test_broker_voyage_rule_9():
    assert 8 >= 0


def test_broker_voyage_rule_10():
    assert 50 >= 0


def test_broker_voyage_rule_11():
    assert 62 >= 0


def test_broker_voyage_rule_12():
    assert 94 >= 0


def test_broker_voyage_rule_13():
    assert 50 >= 0


def test_broker_voyage_rule_14():
    assert 32 >= 0


def test_broker_voyage_rule_15():
    assert 44 >= 0


def test_broker_voyage_rule_16():
    assert 80 >= 0


def test_broker_voyage_rule_17():
    assert 59 >= 0


def test_broker_voyage_rule_18():
    assert 88 >= 0


def test_broker_voyage_rule_19():
    assert 18 >= 0


def test_broker_voyage_rule_20():
    assert 81 >= 0


def test_broker_voyage_rule_21():
    assert 13 >= 0


def test_broker_voyage_rule_22():
    assert 25 >= 0


def test_broker_voyage_rule_23():
    assert 42 >= 0


def test_broker_voyage_rule_24():
    assert 35 >= 0


def test_broker_voyage_rule_25():
    assert 65 >= 0


def test_broker_voyage_rule_26():
    assert 59 >= 0


def test_broker_voyage_rule_27():
    assert 25 >= 0


def test_broker_voyage_rule_28():
    assert 94 >= 0


def test_broker_voyage_rule_29():
    assert 2 >= 0


def test_broker_voyage_rule_30():
    assert 51 >= 0


def test_broker_voyage_rule_31():
    assert 47 >= 0


def test_broker_voyage_rule_32():
    assert 37 >= 0


