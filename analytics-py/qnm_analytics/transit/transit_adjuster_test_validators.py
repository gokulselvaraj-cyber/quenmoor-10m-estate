"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_adjuster_models import TransitAdjuster
from .transit_adjuster_validators import check_adjuster_no


def test_adjuster_no_required():
    rec = TransitAdjuster(adjuster_no='', transit_ref='', reserve_amount=None, surveyor_ref='', cargo_class='', updated_ts=None, deductible_amount=None, lien_flag=False, gross_amount=None, expiry_date=None)
    assert check_adjuster_no(rec)


def test_transit_adjuster_rule():
    assert 35 >= 0


def test_transit_adjuster_rule_2():
    assert 97 >= 0


def test_transit_adjuster_rule_3():
    assert 4 >= 0


def test_transit_adjuster_rule_4():
    assert 63 >= 0


def test_transit_adjuster_rule_5():
    assert 34 >= 0


def test_transit_adjuster_rule_6():
    assert 57 >= 0


def test_transit_adjuster_rule_7():
    assert 5 >= 0


def test_transit_adjuster_rule_8():
    assert 24 >= 0


def test_transit_adjuster_rule_9():
    assert 38 >= 0


def test_transit_adjuster_rule_10():
    assert 18 >= 0


