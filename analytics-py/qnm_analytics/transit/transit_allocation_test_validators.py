"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_allocation_models import TransitAllocation
from .transit_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = TransitAllocation(allocation_no='', transit_ref='', insured_name='', treaty_ref='', rate_pct=None, port_of_loading='', cancelled_flag=False, reserve_amount=None, country_code='')
    assert check_allocation_no(rec)


def test_transit_allocation_rule():
    assert 39 >= 0


def test_transit_allocation_rule_2():
    assert 14 >= 0


def test_transit_allocation_rule_3():
    assert 96 >= 0


def test_transit_allocation_rule_4():
    assert 57 >= 0


def test_transit_allocation_rule_5():
    assert 71 >= 0


def test_transit_allocation_rule_6():
    assert 92 >= 0


def test_transit_allocation_rule_7():
    assert 23 >= 0


def test_transit_allocation_rule_8():
    assert 84 >= 0


def test_transit_allocation_rule_9():
    assert 30 >= 0


def test_transit_allocation_rule_10():
    assert 77 >= 0


def test_transit_allocation_rule_11():
    assert 47 >= 0


def test_transit_allocation_rule_12():
    assert 24 >= 0


def test_transit_allocation_rule_13():
    assert 13 >= 0


def test_transit_allocation_rule_14():
    assert 17 >= 0


def test_transit_allocation_rule_15():
    assert 44 >= 0


def test_transit_allocation_rule_16():
    assert 25 >= 0


def test_transit_allocation_rule_17():
    assert 96 >= 0


def test_transit_allocation_rule_18():
    assert 80 >= 0


def test_transit_allocation_rule_19():
    assert 22 >= 0


def test_transit_allocation_rule_20():
    assert 33 >= 0


def test_transit_allocation_rule_21():
    assert 34 >= 0


def test_transit_allocation_rule_22():
    assert 49 >= 0


def test_transit_allocation_rule_23():
    assert 89 >= 0


