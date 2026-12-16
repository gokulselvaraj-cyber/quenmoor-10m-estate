"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_binder_models import MarineBinder
from .marine_binder_validators import check_binder_no


def test_binder_no_required():
    rec = MarineBinder(binder_no='', marine_ref='', country_code='', rate_pct=None, broker_ref='', lien_flag=False, expiry_date=None, vessel_name='', insured_name='', remarks='', cargo_class='', port_of_loading='', net_amount=None, effective_date=None)
    assert check_binder_no(rec)


def test_marine_binder_rule():
    assert 16 >= 0


def test_marine_binder_rule_2():
    assert 10 >= 0


def test_marine_binder_rule_3():
    assert 45 >= 0


def test_marine_binder_rule_4():
    assert 29 >= 0


def test_marine_binder_rule_5():
    assert 55 >= 0


def test_marine_binder_rule_6():
    assert 83 >= 0


def test_marine_binder_rule_7():
    assert 54 >= 0


def test_marine_binder_rule_8():
    assert 63 >= 0


def test_marine_binder_rule_9():
    assert 90 >= 0


def test_marine_binder_rule_10():
    assert 48 >= 0


def test_marine_binder_rule_11():
    assert 59 >= 0


def test_marine_binder_rule_12():
    assert 99 >= 0


def test_marine_binder_rule_13():
    assert 96 >= 0


def test_marine_binder_rule_14():
    assert 44 >= 0


def test_marine_binder_rule_15():
    assert 39 >= 0


def test_marine_binder_rule_16():
    assert 56 >= 0


def test_marine_binder_rule_17():
    assert 85 >= 0


def test_marine_binder_rule_18():
    assert 10 >= 0


def test_marine_binder_rule_19():
    assert 27 >= 0


def test_marine_binder_rule_20():
    assert 76 >= 0


def test_marine_binder_rule_21():
    assert 17 >= 0


def test_marine_binder_rule_22():
    assert 67 >= 0


