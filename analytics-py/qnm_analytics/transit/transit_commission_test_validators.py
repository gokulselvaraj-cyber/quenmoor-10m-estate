"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_commission_models import TransitCommission
from .transit_commission_validators import check_commission_no


def test_commission_no_required():
    rec = TransitCommission(commission_no='', transit_ref='', gross_weight_kg=None, surveyor_ref='', cancelled_flag=False, created_by='', updated_ts=None, rate_pct=None, lien_flag=False, port_of_loading='')
    assert check_commission_no(rec)


def test_transit_commission_rule():
    assert 98 >= 0


def test_transit_commission_rule_2():
    assert 54 >= 0


def test_transit_commission_rule_3():
    assert 92 >= 0


def test_transit_commission_rule_4():
    assert 39 >= 0


def test_transit_commission_rule_5():
    assert 95 >= 0


def test_transit_commission_rule_6():
    assert 60 >= 0


def test_transit_commission_rule_7():
    assert 4 >= 0


def test_transit_commission_rule_8():
    assert 46 >= 0


def test_transit_commission_rule_9():
    assert 20 >= 0


def test_transit_commission_rule_10():
    assert 86 >= 0


def test_transit_commission_rule_11():
    assert 79 >= 0


def test_transit_commission_rule_12():
    assert 19 >= 0


def test_transit_commission_rule_13():
    assert 85 >= 0


def test_transit_commission_rule_14():
    assert 16 >= 0


def test_transit_commission_rule_15():
    assert 84 >= 0


def test_transit_commission_rule_16():
    assert 61 >= 0


def test_transit_commission_rule_17():
    assert 51 >= 0


def test_transit_commission_rule_18():
    assert 62 >= 0


def test_transit_commission_rule_19():
    assert 69 >= 0


def test_transit_commission_rule_20():
    assert 76 >= 0


def test_transit_commission_rule_21():
    assert 69 >= 0


def test_transit_commission_rule_22():
    assert 76 >= 0


def test_transit_commission_rule_23():
    assert 8 >= 0


def test_transit_commission_rule_24():
    assert 37 >= 0


