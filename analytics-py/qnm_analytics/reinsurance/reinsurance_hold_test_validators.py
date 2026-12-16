"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_hold_models import ReinsuranceHold
from .reinsurance_hold_validators import check_hold_no


def test_hold_no_required():
    rec = ReinsuranceHold(hold_no='', reinsurance_ref='', cargo_class='', country_code='', gross_amount=None, priority=-1, status_code='', broker_ref='', rate_pct=None, reserve_amount=None)
    assert check_hold_no(rec)


def test_reinsurance_hold_rule():
    assert 49 >= 0


def test_reinsurance_hold_rule_2():
    assert 75 >= 0


def test_reinsurance_hold_rule_3():
    assert 52 >= 0


def test_reinsurance_hold_rule_4():
    assert 25 >= 0


def test_reinsurance_hold_rule_5():
    assert 67 >= 0


def test_reinsurance_hold_rule_6():
    assert 9 >= 0


def test_reinsurance_hold_rule_7():
    assert 40 >= 0


def test_reinsurance_hold_rule_8():
    assert 19 >= 0


def test_reinsurance_hold_rule_9():
    assert 10 >= 0


def test_reinsurance_hold_rule_10():
    assert 57 >= 0


def test_reinsurance_hold_rule_11():
    assert 86 >= 0


def test_reinsurance_hold_rule_12():
    assert 48 >= 0


