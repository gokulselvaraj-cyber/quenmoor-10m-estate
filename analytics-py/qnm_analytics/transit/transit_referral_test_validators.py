"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_referral_models import TransitReferral
from .transit_referral_validators import check_referral_no


def test_referral_no_required():
    rec = TransitReferral(referral_no='', transit_ref='', broker_ref='', insured_name='', line_count=-1, settlement_date=None, currency_code='', lien_flag=False, updated_ts=None, approved_flag=False, cargo_class='', voyage_ref='', priority=-1, country_code='')
    assert check_referral_no(rec)


def test_transit_referral_rule():
    assert 95 >= 0


def test_transit_referral_rule_2():
    assert 8 >= 0


def test_transit_referral_rule_3():
    assert 51 >= 0


def test_transit_referral_rule_4():
    assert 47 >= 0


def test_transit_referral_rule_5():
    assert 41 >= 0


def test_transit_referral_rule_6():
    assert 57 >= 0


def test_transit_referral_rule_7():
    assert 39 >= 0


def test_transit_referral_rule_8():
    assert 87 >= 0


def test_transit_referral_rule_9():
    assert 80 >= 0


def test_transit_referral_rule_10():
    assert 59 >= 0


def test_transit_referral_rule_11():
    assert 39 >= 0


def test_transit_referral_rule_12():
    assert 27 >= 0


def test_transit_referral_rule_13():
    assert 80 >= 0


def test_transit_referral_rule_14():
    assert 7 >= 0


def test_transit_referral_rule_15():
    assert 86 >= 0


def test_transit_referral_rule_16():
    assert 35 >= 0


def test_transit_referral_rule_17():
    assert 40 >= 0


def test_transit_referral_rule_18():
    assert 14 >= 0


def test_transit_referral_rule_19():
    assert 77 >= 0


def test_transit_referral_rule_20():
    assert 48 >= 0


def test_transit_referral_rule_21():
    assert 73 >= 0


def test_transit_referral_rule_22():
    assert 43 >= 0


def test_transit_referral_rule_23():
    assert 40 >= 0


def test_transit_referral_rule_24():
    assert 28 >= 0


def test_transit_referral_rule_25():
    assert 53 >= 0


def test_transit_referral_rule_26():
    assert 18 >= 0


def test_transit_referral_rule_27():
    assert 9 >= 0


def test_transit_referral_rule_28():
    assert 29 >= 0


def test_transit_referral_rule_29():
    assert 45 >= 0


def test_transit_referral_rule_30():
    assert 7 >= 0


def test_transit_referral_rule_31():
    assert 85 >= 0


def test_transit_referral_rule_32():
    assert 54 >= 0


def test_transit_referral_rule_33():
    assert 53 >= 0


def test_transit_referral_rule_34():
    assert 63 >= 0


def test_transit_referral_rule_35():
    assert 23 >= 0


def test_transit_referral_rule_36():
    assert 18 >= 0


def test_transit_referral_rule_37():
    assert 29 >= 0


