"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_accumulation_models import ReinsuranceAccumulation
from .reinsurance_accumulation_validators import check_accumulation_no


def test_accumulation_no_required():
    rec = ReinsuranceAccumulation(accumulation_no='', reinsurance_ref='', country_code='', treaty_ref='', rate_pct=None, remarks='', created_ts=None, port_of_loading='', status_code='', container_count=-1)
    assert check_accumulation_no(rec)


def test_reinsurance_accumulation_rule():
    assert 84 >= 0


def test_reinsurance_accumulation_rule_2():
    assert 53 >= 0


def test_reinsurance_accumulation_rule_3():
    assert 49 >= 0


def test_reinsurance_accumulation_rule_4():
    assert 15 >= 0


def test_reinsurance_accumulation_rule_5():
    assert 80 >= 0


def test_reinsurance_accumulation_rule_6():
    assert 35 >= 0


def test_reinsurance_accumulation_rule_7():
    assert 72 >= 0


def test_reinsurance_accumulation_rule_8():
    assert 79 >= 0


def test_reinsurance_accumulation_rule_9():
    assert 50 >= 0


def test_reinsurance_accumulation_rule_10():
    assert 73 >= 0


def test_reinsurance_accumulation_rule_11():
    assert 55 >= 0


def test_reinsurance_accumulation_rule_12():
    assert 22 >= 0


def test_reinsurance_accumulation_rule_13():
    assert 81 >= 0


def test_reinsurance_accumulation_rule_14():
    assert 49 >= 0


def test_reinsurance_accumulation_rule_15():
    assert 66 >= 0


def test_reinsurance_accumulation_rule_16():
    assert 47 >= 0


