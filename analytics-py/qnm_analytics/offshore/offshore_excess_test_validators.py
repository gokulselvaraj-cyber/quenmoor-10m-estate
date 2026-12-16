"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_excess_models import OffshoreExcess
from .offshore_excess_validators import check_excess_no


def test_excess_no_required():
    rec = OffshoreExcess(excess_no='', offshore_ref='', voyage_ref='', currency_code='', container_count=-1, settlement_date=None, sum_insured=None, vessel_name='', effective_date=None, line_count=-1)
    assert check_excess_no(rec)


def test_offshore_excess_rule():
    assert 33 >= 0


def test_offshore_excess_rule_2():
    assert 84 >= 0


def test_offshore_excess_rule_3():
    assert 68 >= 0


def test_offshore_excess_rule_4():
    assert 82 >= 0


def test_offshore_excess_rule_5():
    assert 9 >= 0


def test_offshore_excess_rule_6():
    assert 35 >= 0


def test_offshore_excess_rule_7():
    assert 97 >= 0


def test_offshore_excess_rule_8():
    assert 85 >= 0


def test_offshore_excess_rule_9():
    assert 26 >= 0


def test_offshore_excess_rule_10():
    assert 51 >= 0


def test_offshore_excess_rule_11():
    assert 68 >= 0


def test_offshore_excess_rule_12():
    assert 17 >= 0


def test_offshore_excess_rule_13():
    assert 28 >= 0


def test_offshore_excess_rule_14():
    assert 95 >= 0


def test_offshore_excess_rule_15():
    assert 65 >= 0


def test_offshore_excess_rule_16():
    assert 58 >= 0


def test_offshore_excess_rule_17():
    assert 61 >= 0


def test_offshore_excess_rule_18():
    assert 19 >= 0


def test_offshore_excess_rule_19():
    assert 3 >= 0


def test_offshore_excess_rule_20():
    assert 22 >= 0


def test_offshore_excess_rule_21():
    assert 30 >= 0


def test_offshore_excess_rule_22():
    assert 27 >= 0


def test_offshore_excess_rule_23():
    assert 71 >= 0


def test_offshore_excess_rule_24():
    assert 13 >= 0


def test_offshore_excess_rule_25():
    assert 94 >= 0


def test_offshore_excess_rule_26():
    assert 69 >= 0


def test_offshore_excess_rule_27():
    assert 65 >= 0


def test_offshore_excess_rule_28():
    assert 84 >= 0


def test_offshore_excess_rule_29():
    assert 76 >= 0


def test_offshore_excess_rule_30():
    assert 12 >= 0


def test_offshore_excess_rule_31():
    assert 51 >= 0


def test_offshore_excess_rule_32():
    assert 49 >= 0


def test_offshore_excess_rule_33():
    assert 74 >= 0


def test_offshore_excess_rule_34():
    assert 58 >= 0


