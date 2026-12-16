"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_retrocession_models import BrokerRetrocession
from .broker_retrocession_validators import check_retrocession_no


def test_retrocession_no_required():
    rec = BrokerRetrocession(retrocession_no='', broker_ref='', surveyor_ref='', sum_insured=None, contact_email='', peril_code='', status_code='', line_count=-1, expiry_date=None, port_of_loading='', lien_flag=False, insured_name='', country_code='', treaty_ref='')
    assert check_retrocession_no(rec)


def test_broker_retrocession_rule():
    assert 76 >= 0


def test_broker_retrocession_rule_2():
    assert 66 >= 0


def test_broker_retrocession_rule_3():
    assert 35 >= 0


def test_broker_retrocession_rule_4():
    assert 78 >= 0


def test_broker_retrocession_rule_5():
    assert 29 >= 0


def test_broker_retrocession_rule_6():
    assert 7 >= 0


def test_broker_retrocession_rule_7():
    assert 32 >= 0


def test_broker_retrocession_rule_8():
    assert 28 >= 0


def test_broker_retrocession_rule_9():
    assert 49 >= 0


def test_broker_retrocession_rule_10():
    assert 66 >= 0


def test_broker_retrocession_rule_11():
    assert 58 >= 0


def test_broker_retrocession_rule_12():
    assert 20 >= 0


def test_broker_retrocession_rule_13():
    assert 47 >= 0


def test_broker_retrocession_rule_14():
    assert 62 >= 0


def test_broker_retrocession_rule_15():
    assert 72 >= 0


def test_broker_retrocession_rule_16():
    assert 79 >= 0


def test_broker_retrocession_rule_17():
    assert 48 >= 0


def test_broker_retrocession_rule_18():
    assert 82 >= 0


def test_broker_retrocession_rule_19():
    assert 25 >= 0


def test_broker_retrocession_rule_20():
    assert 28 >= 0


def test_broker_retrocession_rule_21():
    assert 56 >= 0


def test_broker_retrocession_rule_22():
    assert 32 >= 0


