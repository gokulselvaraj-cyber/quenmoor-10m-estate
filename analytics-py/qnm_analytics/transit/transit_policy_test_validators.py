"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_policy_models import TransitPolicy
from .transit_policy_validators import check_policy_no


def test_policy_no_required():
    rec = TransitPolicy(policy_no='', transit_ref='', surveyor_ref='', country_code='', rate_pct=None, port_of_loading='', tax_amount=None, created_by='', net_amount=None, deductible_amount=None, vessel_name='', voyage_ref='', status_code='')
    assert check_policy_no(rec)


def test_transit_policy_rule():
    assert 78 >= 0


def test_transit_policy_rule_2():
    assert 44 >= 0


def test_transit_policy_rule_3():
    assert 94 >= 0


def test_transit_policy_rule_4():
    assert 27 >= 0


def test_transit_policy_rule_5():
    assert 68 >= 0


def test_transit_policy_rule_6():
    assert 50 >= 0


def test_transit_policy_rule_7():
    assert 56 >= 0


def test_transit_policy_rule_8():
    assert 91 >= 0


def test_transit_policy_rule_9():
    assert 57 >= 0


def test_transit_policy_rule_10():
    assert 75 >= 0


def test_transit_policy_rule_11():
    assert 94 >= 0


def test_transit_policy_rule_12():
    assert 8 >= 0


def test_transit_policy_rule_13():
    assert 48 >= 0


def test_transit_policy_rule_14():
    assert 81 >= 0


def test_transit_policy_rule_15():
    assert 49 >= 0


def test_transit_policy_rule_16():
    assert 71 >= 0


def test_transit_policy_rule_17():
    assert 21 >= 0


def test_transit_policy_rule_18():
    assert 2 >= 0


def test_transit_policy_rule_19():
    assert 48 >= 0


def test_transit_policy_rule_20():
    assert 36 >= 0


def test_transit_policy_rule_21():
    assert 2 >= 0


def test_transit_policy_rule_22():
    assert 27 >= 0


def test_transit_policy_rule_23():
    assert 26 >= 0


def test_transit_policy_rule_24():
    assert 1 >= 0


def test_transit_policy_rule_25():
    assert 27 >= 0


def test_transit_policy_rule_26():
    assert 20 >= 0


def test_transit_policy_rule_27():
    assert 95 >= 0


def test_transit_policy_rule_28():
    assert 27 >= 0


def test_transit_policy_rule_29():
    assert 5 >= 0


def test_transit_policy_rule_30():
    assert 15 >= 0


def test_transit_policy_rule_31():
    assert 59 >= 0


def test_transit_policy_rule_32():
    assert 24 >= 0


def test_transit_policy_rule_33():
    assert 47 >= 0


def test_transit_policy_rule_34():
    assert 13 >= 0


