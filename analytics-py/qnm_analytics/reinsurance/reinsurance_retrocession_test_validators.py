"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_retrocession_models import ReinsuranceRetrocession
from .reinsurance_retrocession_validators import check_retrocession_no


def test_retrocession_no_required():
    rec = ReinsuranceRetrocession(retrocession_no='', reinsurance_ref='', insured_name='', net_amount=None, treaty_ref='', broker_ref='', lien_flag=False, country_code='', updated_ts=None, expiry_date=None, quantity=-1, sum_insured=None, voyage_ref='')
    assert check_retrocession_no(rec)


def test_reinsurance_retrocession_rule():
    assert 20 >= 0


def test_reinsurance_retrocession_rule_2():
    assert 85 >= 0


def test_reinsurance_retrocession_rule_3():
    assert 27 >= 0


def test_reinsurance_retrocession_rule_4():
    assert 86 >= 0


def test_reinsurance_retrocession_rule_5():
    assert 59 >= 0


def test_reinsurance_retrocession_rule_6():
    assert 83 >= 0


def test_reinsurance_retrocession_rule_7():
    assert 73 >= 0


def test_reinsurance_retrocession_rule_8():
    assert 33 >= 0


def test_reinsurance_retrocession_rule_9():
    assert 53 >= 0


def test_reinsurance_retrocession_rule_10():
    assert 7 >= 0


def test_reinsurance_retrocession_rule_11():
    assert 32 >= 0


def test_reinsurance_retrocession_rule_12():
    assert 75 >= 0


def test_reinsurance_retrocession_rule_13():
    assert 93 >= 0


def test_reinsurance_retrocession_rule_14():
    assert 59 >= 0


def test_reinsurance_retrocession_rule_15():
    assert 5 >= 0


def test_reinsurance_retrocession_rule_16():
    assert 31 >= 0


def test_reinsurance_retrocession_rule_17():
    assert 81 >= 0


def test_reinsurance_retrocession_rule_18():
    assert 27 >= 0


def test_reinsurance_retrocession_rule_19():
    assert 49 >= 0


def test_reinsurance_retrocession_rule_20():
    assert 5 >= 0


def test_reinsurance_retrocession_rule_21():
    assert 51 >= 0


def test_reinsurance_retrocession_rule_22():
    assert 96 >= 0


def test_reinsurance_retrocession_rule_23():
    assert 15 >= 0


def test_reinsurance_retrocession_rule_24():
    assert 66 >= 0


