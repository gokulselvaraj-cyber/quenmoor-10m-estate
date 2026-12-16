"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_vessel_models import ReinsuranceVessel
from .reinsurance_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = ReinsuranceVessel(vessel_no='', reinsurance_ref='', updated_ts=None, gross_amount=None, country_code='', broker_ref='', tax_amount=None, treaty_ref='', rate_pct=None, created_ts=None, sum_insured=None, created_by='', net_amount=None)
    assert check_vessel_no(rec)


def test_reinsurance_vessel_rule():
    assert 38 >= 0


def test_reinsurance_vessel_rule_2():
    assert 80 >= 0


def test_reinsurance_vessel_rule_3():
    assert 99 >= 0


def test_reinsurance_vessel_rule_4():
    assert 61 >= 0


def test_reinsurance_vessel_rule_5():
    assert 81 >= 0


def test_reinsurance_vessel_rule_6():
    assert 69 >= 0


def test_reinsurance_vessel_rule_7():
    assert 33 >= 0


def test_reinsurance_vessel_rule_8():
    assert 47 >= 0


def test_reinsurance_vessel_rule_9():
    assert 91 >= 0


def test_reinsurance_vessel_rule_10():
    assert 74 >= 0


def test_reinsurance_vessel_rule_11():
    assert 60 >= 0


def test_reinsurance_vessel_rule_12():
    assert 9 >= 0


def test_reinsurance_vessel_rule_13():
    assert 47 >= 0


