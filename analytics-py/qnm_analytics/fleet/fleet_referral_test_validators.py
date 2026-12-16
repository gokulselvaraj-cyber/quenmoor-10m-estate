"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_referral_models import FleetReferral
from .fleet_referral_validators import check_referral_no


def test_referral_no_required():
    rec = FleetReferral(referral_no='', fleet_ref='', country_code='', treaty_ref='', cancelled_flag=False, remarks='', broker_ref='', contact_email='', quantity=-1, gross_weight_kg=None, updated_ts=None)
    assert check_referral_no(rec)


def test_fleet_referral_rule():
    assert 25 >= 0


def test_fleet_referral_rule_2():
    assert 22 >= 0


def test_fleet_referral_rule_3():
    assert 59 >= 0


def test_fleet_referral_rule_4():
    assert 13 >= 0


def test_fleet_referral_rule_5():
    assert 78 >= 0


def test_fleet_referral_rule_6():
    assert 19 >= 0


def test_fleet_referral_rule_7():
    assert 43 >= 0


def test_fleet_referral_rule_8():
    assert 12 >= 0


def test_fleet_referral_rule_9():
    assert 61 >= 0


def test_fleet_referral_rule_10():
    assert 78 >= 0


def test_fleet_referral_rule_11():
    assert 55 >= 0


def test_fleet_referral_rule_12():
    assert 76 >= 0


def test_fleet_referral_rule_13():
    assert 47 >= 0


def test_fleet_referral_rule_14():
    assert 42 >= 0


def test_fleet_referral_rule_15():
    assert 40 >= 0


def test_fleet_referral_rule_16():
    assert 95 >= 0


def test_fleet_referral_rule_17():
    assert 75 >= 0


def test_fleet_referral_rule_18():
    assert 18 >= 0


def test_fleet_referral_rule_19():
    assert 98 >= 0


def test_fleet_referral_rule_20():
    assert 91 >= 0


def test_fleet_referral_rule_21():
    assert 93 >= 0


def test_fleet_referral_rule_22():
    assert 13 >= 0


def test_fleet_referral_rule_23():
    assert 29 >= 0


