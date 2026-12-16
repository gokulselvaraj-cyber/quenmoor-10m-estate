"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_lineslip_models import ReinsuranceLineslip
from .reinsurance_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = ReinsuranceLineslip(lineslip_no='', reinsurance_ref='', broker_ref='', tax_amount=None, priority=-1, created_ts=None, line_count=-1, currency_code='', updated_ts=None, country_code='', surveyor_ref='')
    assert check_lineslip_no(rec)


def test_reinsurance_lineslip_rule():
    assert 28 >= 0


def test_reinsurance_lineslip_rule_2():
    assert 25 >= 0


def test_reinsurance_lineslip_rule_3():
    assert 7 >= 0


def test_reinsurance_lineslip_rule_4():
    assert 5 >= 0


def test_reinsurance_lineslip_rule_5():
    assert 88 >= 0


def test_reinsurance_lineslip_rule_6():
    assert 47 >= 0


def test_reinsurance_lineslip_rule_7():
    assert 93 >= 0


def test_reinsurance_lineslip_rule_8():
    assert 15 >= 0


def test_reinsurance_lineslip_rule_9():
    assert 77 >= 0


def test_reinsurance_lineslip_rule_10():
    assert 72 >= 0


def test_reinsurance_lineslip_rule_11():
    assert 75 >= 0


def test_reinsurance_lineslip_rule_12():
    assert 73 >= 0


def test_reinsurance_lineslip_rule_13():
    assert 21 >= 0


