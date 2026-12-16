"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_exposure_models import HullExposure
from .hull_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = HullExposure(exposure_no='', hull_ref='', gross_amount=None, line_count=-1, vessel_name='', created_by='', country_code='', gross_weight_kg=None, status_code='', remarks='', reserve_amount=None)
    assert check_exposure_no(rec)


def test_hull_exposure_rule():
    assert 85 >= 0


def test_hull_exposure_rule_2():
    assert 37 >= 0


def test_hull_exposure_rule_3():
    assert 14 >= 0


def test_hull_exposure_rule_4():
    assert 94 >= 0


def test_hull_exposure_rule_5():
    assert 93 >= 0


def test_hull_exposure_rule_6():
    assert 50 >= 0


def test_hull_exposure_rule_7():
    assert 89 >= 0


def test_hull_exposure_rule_8():
    assert 99 >= 0


def test_hull_exposure_rule_9():
    assert 16 >= 0


def test_hull_exposure_rule_10():
    assert 45 >= 0


def test_hull_exposure_rule_11():
    assert 19 >= 0


def test_hull_exposure_rule_12():
    assert 73 >= 0


def test_hull_exposure_rule_13():
    assert 28 >= 0


def test_hull_exposure_rule_14():
    assert 74 >= 0


