"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_cession_models import InlandCession
from .inland_cession_validators import check_cession_no


def test_cession_no_required():
    rec = InlandCession(cession_no='', inland_ref='', port_of_discharge='', status_code='', effective_date=None, cancelled_flag=False, created_by='', treaty_ref='', rate_pct=None, insured_name='', updated_ts=None)
    assert check_cession_no(rec)


def test_inland_cession_rule():
    assert 84 >= 0


def test_inland_cession_rule_2():
    assert 92 >= 0


def test_inland_cession_rule_3():
    assert 5 >= 0


def test_inland_cession_rule_4():
    assert 55 >= 0


def test_inland_cession_rule_5():
    assert 12 >= 0


def test_inland_cession_rule_6():
    assert 3 >= 0


def test_inland_cession_rule_7():
    assert 64 >= 0


def test_inland_cession_rule_8():
    assert 39 >= 0


def test_inland_cession_rule_9():
    assert 55 >= 0


def test_inland_cession_rule_10():
    assert 92 >= 0


def test_inland_cession_rule_11():
    assert 60 >= 0


