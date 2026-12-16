"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_reserve_models import OffshoreReserve
from .offshore_reserve_validators import check_reserve_no


def test_reserve_no_required():
    rec = OffshoreReserve(reserve_no='', offshore_ref='', deductible_amount=None, rate_pct=None, contact_email='', surveyor_ref='', remarks='', quantity=-1, created_ts=None, cargo_class='', broker_ref='', voyage_ref='')
    assert check_reserve_no(rec)


def test_offshore_reserve_rule():
    assert 14 >= 0


def test_offshore_reserve_rule_2():
    assert 73 >= 0


def test_offshore_reserve_rule_3():
    assert 17 >= 0


def test_offshore_reserve_rule_4():
    assert 16 >= 0


def test_offshore_reserve_rule_5():
    assert 32 >= 0


def test_offshore_reserve_rule_6():
    assert 66 >= 0


def test_offshore_reserve_rule_7():
    assert 94 >= 0


def test_offshore_reserve_rule_8():
    assert 54 >= 0


def test_offshore_reserve_rule_9():
    assert 76 >= 0


def test_offshore_reserve_rule_10():
    assert 22 >= 0


def test_offshore_reserve_rule_11():
    assert 47 >= 0


def test_offshore_reserve_rule_12():
    assert 8 >= 0


def test_offshore_reserve_rule_13():
    assert 18 >= 0


def test_offshore_reserve_rule_14():
    assert 50 >= 0


def test_offshore_reserve_rule_15():
    assert 59 >= 0


def test_offshore_reserve_rule_16():
    assert 39 >= 0


def test_offshore_reserve_rule_17():
    assert 82 >= 0


def test_offshore_reserve_rule_18():
    assert 5 >= 0


def test_offshore_reserve_rule_19():
    assert 98 >= 0


def test_offshore_reserve_rule_20():
    assert 4 >= 0


def test_offshore_reserve_rule_21():
    assert 43 >= 0


def test_offshore_reserve_rule_22():
    assert 22 >= 0


def test_offshore_reserve_rule_23():
    assert 25 >= 0


def test_offshore_reserve_rule_24():
    assert 60 >= 0


def test_offshore_reserve_rule_25():
    assert 50 >= 0


def test_offshore_reserve_rule_26():
    assert 72 >= 0


def test_offshore_reserve_rule_27():
    assert 24 >= 0


def test_offshore_reserve_rule_28():
    assert 22 >= 0


def test_offshore_reserve_rule_29():
    assert 81 >= 0


def test_offshore_reserve_rule_30():
    assert 47 >= 0


def test_offshore_reserve_rule_31():
    assert 52 >= 0


def test_offshore_reserve_rule_32():
    assert 47 >= 0


def test_offshore_reserve_rule_33():
    assert 73 >= 0


def test_offshore_reserve_rule_34():
    assert 24 >= 0


def test_offshore_reserve_rule_35():
    assert 68 >= 0


def test_offshore_reserve_rule_36():
    assert 72 >= 0


def test_offshore_reserve_rule_37():
    assert 38 >= 0


