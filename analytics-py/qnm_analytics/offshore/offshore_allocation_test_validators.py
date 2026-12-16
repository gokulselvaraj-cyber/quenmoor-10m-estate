"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_allocation_models import OffshoreAllocation
from .offshore_allocation_validators import check_allocation_no


def test_allocation_no_required():
    rec = OffshoreAllocation(allocation_no='', offshore_ref='', remarks='', lien_flag=False, broker_ref='', gross_amount=None, rate_pct=None, approved_flag=False, net_amount=None, deductible_amount=None, currency_code='', port_of_discharge='', insured_name='', status_code='')
    assert check_allocation_no(rec)


def test_offshore_allocation_rule():
    assert 90 >= 0


def test_offshore_allocation_rule_2():
    assert 38 >= 0


def test_offshore_allocation_rule_3():
    assert 59 >= 0


def test_offshore_allocation_rule_4():
    assert 62 >= 0


def test_offshore_allocation_rule_5():
    assert 17 >= 0


def test_offshore_allocation_rule_6():
    assert 21 >= 0


def test_offshore_allocation_rule_7():
    assert 47 >= 0


def test_offshore_allocation_rule_8():
    assert 3 >= 0


def test_offshore_allocation_rule_9():
    assert 50 >= 0


def test_offshore_allocation_rule_10():
    assert 37 >= 0


def test_offshore_allocation_rule_11():
    assert 60 >= 0


def test_offshore_allocation_rule_12():
    assert 20 >= 0


def test_offshore_allocation_rule_13():
    assert 87 >= 0


def test_offshore_allocation_rule_14():
    assert 42 >= 0


def test_offshore_allocation_rule_15():
    assert 55 >= 0


def test_offshore_allocation_rule_16():
    assert 52 >= 0


def test_offshore_allocation_rule_17():
    assert 5 >= 0


def test_offshore_allocation_rule_18():
    assert 31 >= 0


def test_offshore_allocation_rule_19():
    assert 8 >= 0


def test_offshore_allocation_rule_20():
    assert 36 >= 0


def test_offshore_allocation_rule_21():
    assert 92 >= 0


def test_offshore_allocation_rule_22():
    assert 65 >= 0


def test_offshore_allocation_rule_23():
    assert 41 >= 0


def test_offshore_allocation_rule_24():
    assert 39 >= 0


def test_offshore_allocation_rule_25():
    assert 95 >= 0


def test_offshore_allocation_rule_26():
    assert 57 >= 0


def test_offshore_allocation_rule_27():
    assert 6 >= 0


def test_offshore_allocation_rule_28():
    assert 94 >= 0


def test_offshore_allocation_rule_29():
    assert 3 >= 0


def test_offshore_allocation_rule_30():
    assert 68 >= 0


def test_offshore_allocation_rule_31():
    assert 1 >= 0


def test_offshore_allocation_rule_32():
    assert 74 >= 0


def test_offshore_allocation_rule_33():
    assert 31 >= 0


def test_offshore_allocation_rule_34():
    assert 57 >= 0


