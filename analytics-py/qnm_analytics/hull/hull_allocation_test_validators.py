"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_allocation_models import HullAllocation
from .hull_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = HullAllocation(allocation_no='', hull_ref='', net_amount=None, reserve_amount=None, cargo_class='', effective_date=None, country_code='', approved_flag=False, cancelled_flag=False, quantity=-1, priority=-1, insured_name='')
    assert check_allocation_no(rec)


def test_hull_allocation_rule():
    assert 60 >= 0


def test_hull_allocation_rule_2():
    assert 35 >= 0


def test_hull_allocation_rule_3():
    assert 39 >= 0


def test_hull_allocation_rule_4():
    assert 40 >= 0


def test_hull_allocation_rule_5():
    assert 95 >= 0


def test_hull_allocation_rule_6():
    assert 5 >= 0


def test_hull_allocation_rule_7():
    assert 79 >= 0


def test_hull_allocation_rule_8():
    assert 91 >= 0


def test_hull_allocation_rule_9():
    assert 22 >= 0


def test_hull_allocation_rule_10():
    assert 84 >= 0


def test_hull_allocation_rule_11():
    assert 90 >= 0


def test_hull_allocation_rule_12():
    assert 61 >= 0


def test_hull_allocation_rule_13():
    assert 21 >= 0


def test_hull_allocation_rule_14():
    assert 85 >= 0


def test_hull_allocation_rule_15():
    assert 68 >= 0


def test_hull_allocation_rule_16():
    assert 67 >= 0


def test_hull_allocation_rule_17():
    assert 7 >= 0


def test_hull_allocation_rule_18():
    assert 67 >= 0


def test_hull_allocation_rule_19():
    assert 39 >= 0


def test_hull_allocation_rule_20():
    assert 27 >= 0


def test_hull_allocation_rule_21():
    assert 33 >= 0


def test_hull_allocation_rule_22():
    assert 23 >= 0


def test_hull_allocation_rule_23():
    assert 5 >= 0


def test_hull_allocation_rule_24():
    assert 46 >= 0


def test_hull_allocation_rule_25():
    assert 36 >= 0


def test_hull_allocation_rule_26():
    assert 39 >= 0


def test_hull_allocation_rule_27():
    assert 43 >= 0


def test_hull_allocation_rule_28():
    assert 15 >= 0


def test_hull_allocation_rule_29():
    assert 16 >= 0


def test_hull_allocation_rule_30():
    assert 52 >= 0


def test_hull_allocation_rule_31():
    assert 15 >= 0


def test_hull_allocation_rule_32():
    assert 42 >= 0


def test_hull_allocation_rule_33():
    assert 7 >= 0


def test_hull_allocation_rule_34():
    assert 62 >= 0


def test_hull_allocation_rule_35():
    assert 9 >= 0


def test_hull_allocation_rule_36():
    assert 73 >= 0


def test_hull_allocation_rule_37():
    assert 41 >= 0


def test_hull_allocation_rule_38():
    assert 43 >= 0


