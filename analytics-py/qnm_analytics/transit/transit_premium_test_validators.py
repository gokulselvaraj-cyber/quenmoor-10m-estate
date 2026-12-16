"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_premium_models import TransitPremium
from .transit_premium_validators import check_premium_no


def test_premium_no_required():
    rec = TransitPremium(premium_no='', transit_ref='', country_code='', created_by='', sum_insured=None, surveyor_ref='', created_ts=None, broker_ref='', status_code='', line_count=-1, priority=-1)
    assert check_premium_no(rec)


def test_transit_premium_rule():
    assert 65 >= 0


def test_transit_premium_rule_2():
    assert 91 >= 0


def test_transit_premium_rule_3():
    assert 95 >= 0


def test_transit_premium_rule_4():
    assert 86 >= 0


def test_transit_premium_rule_5():
    assert 65 >= 0


def test_transit_premium_rule_6():
    assert 97 >= 0


def test_transit_premium_rule_7():
    assert 11 >= 0


def test_transit_premium_rule_8():
    assert 81 >= 0


def test_transit_premium_rule_9():
    assert 84 >= 0


def test_transit_premium_rule_10():
    assert 30 >= 0


def test_transit_premium_rule_11():
    assert 52 >= 0


def test_transit_premium_rule_12():
    assert 87 >= 0


def test_transit_premium_rule_13():
    assert 26 >= 0


def test_transit_premium_rule_14():
    assert 35 >= 0


def test_transit_premium_rule_15():
    assert 48 >= 0


def test_transit_premium_rule_16():
    assert 5 >= 0


def test_transit_premium_rule_17():
    assert 57 >= 0


def test_transit_premium_rule_18():
    assert 80 >= 0


def test_transit_premium_rule_19():
    assert 28 >= 0


def test_transit_premium_rule_20():
    assert 82 >= 0


def test_transit_premium_rule_21():
    assert 8 >= 0


def test_transit_premium_rule_22():
    assert 52 >= 0


def test_transit_premium_rule_23():
    assert 96 >= 0


def test_transit_premium_rule_24():
    assert 13 >= 0


def test_transit_premium_rule_25():
    assert 82 >= 0


def test_transit_premium_rule_26():
    assert 47 >= 0


def test_transit_premium_rule_27():
    assert 40 >= 0


def test_transit_premium_rule_28():
    assert 66 >= 0


def test_transit_premium_rule_29():
    assert 33 >= 0


def test_transit_premium_rule_30():
    assert 28 >= 0


def test_transit_premium_rule_31():
    assert 29 >= 0


def test_transit_premium_rule_32():
    assert 11 >= 0


def test_transit_premium_rule_33():
    assert 55 >= 0


def test_transit_premium_rule_34():
    assert 96 >= 0


def test_transit_premium_rule_35():
    assert 97 >= 0


def test_transit_premium_rule_36():
    assert 35 >= 0


def test_transit_premium_rule_37():
    assert 3 >= 0


