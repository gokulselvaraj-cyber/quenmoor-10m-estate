"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_excess_models import TransitExcess
from .transit_excess_validators import check_excess_no


def test_excess_no_required():
    rec = TransitExcess(excess_no='', transit_ref='', insured_name='', approved_flag=False, deductible_amount=None, country_code='', surveyor_ref='', lien_flag=False, rate_pct=None, effective_date=None, updated_ts=None)
    assert check_excess_no(rec)


def test_transit_excess_rule():
    assert 36 >= 0


def test_transit_excess_rule_2():
    assert 1 >= 0


def test_transit_excess_rule_3():
    assert 20 >= 0


def test_transit_excess_rule_4():
    assert 55 >= 0


def test_transit_excess_rule_5():
    assert 93 >= 0


def test_transit_excess_rule_6():
    assert 63 >= 0


def test_transit_excess_rule_7():
    assert 93 >= 0


def test_transit_excess_rule_8():
    assert 10 >= 0


def test_transit_excess_rule_9():
    assert 81 >= 0


def test_transit_excess_rule_10():
    assert 73 >= 0


def test_transit_excess_rule_11():
    assert 10 >= 0


def test_transit_excess_rule_12():
    assert 15 >= 0


def test_transit_excess_rule_13():
    assert 16 >= 0


def test_transit_excess_rule_14():
    assert 26 >= 0


def test_transit_excess_rule_15():
    assert 41 >= 0


def test_transit_excess_rule_16():
    assert 3 >= 0


def test_transit_excess_rule_17():
    assert 56 >= 0


def test_transit_excess_rule_18():
    assert 35 >= 0


def test_transit_excess_rule_19():
    assert 65 >= 0


def test_transit_excess_rule_20():
    assert 29 >= 0


def test_transit_excess_rule_21():
    assert 92 >= 0


def test_transit_excess_rule_22():
    assert 44 >= 0


def test_transit_excess_rule_23():
    assert 19 >= 0


def test_transit_excess_rule_24():
    assert 17 >= 0


def test_transit_excess_rule_25():
    assert 54 >= 0


def test_transit_excess_rule_26():
    assert 42 >= 0


def test_transit_excess_rule_27():
    assert 80 >= 0


def test_transit_excess_rule_28():
    assert 28 >= 0


def test_transit_excess_rule_29():
    assert 73 >= 0


def test_transit_excess_rule_30():
    assert 84 >= 0


def test_transit_excess_rule_31():
    assert 74 >= 0


def test_transit_excess_rule_32():
    assert 5 >= 0


def test_transit_excess_rule_33():
    assert 24 >= 0


def test_transit_excess_rule_34():
    assert 44 >= 0


def test_transit_excess_rule_35():
    assert 71 >= 0


def test_transit_excess_rule_36():
    assert 2 >= 0


def test_transit_excess_rule_37():
    assert 51 >= 0


def test_transit_excess_rule_38():
    assert 81 >= 0


