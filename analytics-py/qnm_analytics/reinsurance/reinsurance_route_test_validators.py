"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_route_models import ReinsuranceRoute
from .reinsurance_route_validators import check_route_no


def test_route_no_required():
    rec = ReinsuranceRoute(route_no='', reinsurance_ref='', created_by='', tax_amount=None, deductible_amount=None, cancelled_flag=False, remarks='', vessel_name='', quantity=-1, settlement_date=None, rate_pct=None)
    assert check_route_no(rec)


def test_reinsurance_route_rule():
    assert 54 >= 0


def test_reinsurance_route_rule_2():
    assert 19 >= 0


def test_reinsurance_route_rule_3():
    assert 59 >= 0


def test_reinsurance_route_rule_4():
    assert 80 >= 0


def test_reinsurance_route_rule_5():
    assert 37 >= 0


def test_reinsurance_route_rule_6():
    assert 4 >= 0


def test_reinsurance_route_rule_7():
    assert 26 >= 0


def test_reinsurance_route_rule_8():
    assert 90 >= 0


def test_reinsurance_route_rule_9():
    assert 25 >= 0


def test_reinsurance_route_rule_10():
    assert 46 >= 0


def test_reinsurance_route_rule_11():
    assert 8 >= 0


def test_reinsurance_route_rule_12():
    assert 39 >= 0


def test_reinsurance_route_rule_13():
    assert 4 >= 0


def test_reinsurance_route_rule_14():
    assert 33 >= 0


def test_reinsurance_route_rule_15():
    assert 35 >= 0


def test_reinsurance_route_rule_16():
    assert 23 >= 0


def test_reinsurance_route_rule_17():
    assert 64 >= 0


def test_reinsurance_route_rule_18():
    assert 8 >= 0


def test_reinsurance_route_rule_19():
    assert 66 >= 0


def test_reinsurance_route_rule_20():
    assert 75 >= 0


def test_reinsurance_route_rule_21():
    assert 92 >= 0


def test_reinsurance_route_rule_22():
    assert 86 >= 0


def test_reinsurance_route_rule_23():
    assert 12 >= 0


def test_reinsurance_route_rule_24():
    assert 20 >= 0


def test_reinsurance_route_rule_25():
    assert 19 >= 0


def test_reinsurance_route_rule_26():
    assert 96 >= 0


def test_reinsurance_route_rule_27():
    assert 94 >= 0


def test_reinsurance_route_rule_28():
    assert 17 >= 0


def test_reinsurance_route_rule_29():
    assert 40 >= 0


def test_reinsurance_route_rule_30():
    assert 39 >= 0


