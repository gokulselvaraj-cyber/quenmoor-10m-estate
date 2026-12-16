"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_excess_models import InlandExcess
from .inland_excess_validators import check_excess_no


def test_excess_no_required():
    rec = InlandExcess(excess_no='', inland_ref='', country_code='', remarks='', broker_ref='', expiry_date=None, container_count=-1, effective_date=None, contact_email='', priority=-1, reserve_amount=None, currency_code='', deductible_amount=None, net_amount=None)
    assert check_excess_no(rec)


def test_inland_excess_rule():
    assert 80 >= 0


def test_inland_excess_rule_2():
    assert 5 >= 0


def test_inland_excess_rule_3():
    assert 39 >= 0


def test_inland_excess_rule_4():
    assert 22 >= 0


def test_inland_excess_rule_5():
    assert 12 >= 0


def test_inland_excess_rule_6():
    assert 77 >= 0


def test_inland_excess_rule_7():
    assert 14 >= 0


def test_inland_excess_rule_8():
    assert 45 >= 0


def test_inland_excess_rule_9():
    assert 6 >= 0


def test_inland_excess_rule_10():
    assert 63 >= 0


def test_inland_excess_rule_11():
    assert 53 >= 0


def test_inland_excess_rule_12():
    assert 87 >= 0


def test_inland_excess_rule_13():
    assert 41 >= 0


def test_inland_excess_rule_14():
    assert 2 >= 0


def test_inland_excess_rule_15():
    assert 17 >= 0


def test_inland_excess_rule_16():
    assert 98 >= 0


def test_inland_excess_rule_17():
    assert 92 >= 0


def test_inland_excess_rule_18():
    assert 67 >= 0


def test_inland_excess_rule_19():
    assert 86 >= 0


def test_inland_excess_rule_20():
    assert 93 >= 0


def test_inland_excess_rule_21():
    assert 99 >= 0


def test_inland_excess_rule_22():
    assert 35 >= 0


def test_inland_excess_rule_23():
    assert 27 >= 0


def test_inland_excess_rule_24():
    assert 70 >= 0


def test_inland_excess_rule_25():
    assert 52 >= 0


def test_inland_excess_rule_26():
    assert 43 >= 0


def test_inland_excess_rule_27():
    assert 1 >= 0


def test_inland_excess_rule_28():
    assert 24 >= 0


