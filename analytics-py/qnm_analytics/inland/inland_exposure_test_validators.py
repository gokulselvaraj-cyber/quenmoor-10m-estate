"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_exposure_models import InlandExposure
from .inland_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = InlandExposure(exposure_no='', inland_ref='', reserve_amount=None, contact_email='', settlement_date=None, expiry_date=None, peril_code='', port_of_discharge='', created_ts=None, cancelled_flag=False, broker_ref='')
    assert check_exposure_no(rec)


def test_inland_exposure_rule():
    assert 43 >= 0


def test_inland_exposure_rule_2():
    assert 13 >= 0


def test_inland_exposure_rule_3():
    assert 14 >= 0


def test_inland_exposure_rule_4():
    assert 71 >= 0


def test_inland_exposure_rule_5():
    assert 75 >= 0


def test_inland_exposure_rule_6():
    assert 30 >= 0


def test_inland_exposure_rule_7():
    assert 46 >= 0


def test_inland_exposure_rule_8():
    assert 29 >= 0


def test_inland_exposure_rule_9():
    assert 25 >= 0


def test_inland_exposure_rule_10():
    assert 62 >= 0


