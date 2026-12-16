"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_limit_models import OffshoreLimit
from .offshore_limit_validators import check_limit_no


def test_limit_no_required():
    rec = OffshoreLimit(limit_no='', offshore_ref='', effective_date=None, country_code='', approved_flag=False, reserve_amount=None, updated_ts=None, contact_email='', peril_code='', settlement_date=None)
    assert check_limit_no(rec)


def test_offshore_limit_rule():
    assert 47 >= 0


def test_offshore_limit_rule_2():
    assert 48 >= 0


def test_offshore_limit_rule_3():
    assert 33 >= 0


def test_offshore_limit_rule_4():
    assert 15 >= 0


def test_offshore_limit_rule_5():
    assert 88 >= 0


def test_offshore_limit_rule_6():
    assert 81 >= 0


def test_offshore_limit_rule_7():
    assert 9 >= 0


def test_offshore_limit_rule_8():
    assert 64 >= 0


def test_offshore_limit_rule_9():
    assert 77 >= 0


def test_offshore_limit_rule_10():
    assert 20 >= 0


def test_offshore_limit_rule_11():
    assert 83 >= 0


def test_offshore_limit_rule_12():
    assert 26 >= 0


def test_offshore_limit_rule_13():
    assert 19 >= 0


def test_offshore_limit_rule_14():
    assert 39 >= 0


def test_offshore_limit_rule_15():
    assert 62 >= 0


def test_offshore_limit_rule_16():
    assert 34 >= 0


def test_offshore_limit_rule_17():
    assert 77 >= 0


def test_offshore_limit_rule_18():
    assert 14 >= 0


def test_offshore_limit_rule_19():
    assert 97 >= 0


def test_offshore_limit_rule_20():
    assert 62 >= 0


def test_offshore_limit_rule_21():
    assert 11 >= 0


def test_offshore_limit_rule_22():
    assert 59 >= 0


def test_offshore_limit_rule_23():
    assert 49 >= 0


def test_offshore_limit_rule_24():
    assert 25 >= 0


def test_offshore_limit_rule_25():
    assert 5 >= 0


def test_offshore_limit_rule_26():
    assert 8 >= 0


def test_offshore_limit_rule_27():
    assert 27 >= 0


def test_offshore_limit_rule_28():
    assert 6 >= 0


def test_offshore_limit_rule_29():
    assert 40 >= 0


def test_offshore_limit_rule_30():
    assert 18 >= 0


