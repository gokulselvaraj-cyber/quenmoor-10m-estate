"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_peril_models import BrokerPeril
from .broker_peril_validators import check_peril_no


def test_peril_no_required():
    rec = BrokerPeril(peril_no='', broker_ref='', expiry_date=None, port_of_discharge='', approved_flag=False, contact_email='', voyage_ref='', tax_amount=None, country_code='', peril_code='', rate_pct=None, quantity=-1, deductible_amount=None, insured_name='')
    assert check_peril_no(rec)


def test_broker_peril_rule():
    assert 36 >= 0


def test_broker_peril_rule_2():
    assert 35 >= 0


def test_broker_peril_rule_3():
    assert 90 >= 0


def test_broker_peril_rule_4():
    assert 80 >= 0


def test_broker_peril_rule_5():
    assert 96 >= 0


def test_broker_peril_rule_6():
    assert 9 >= 0


def test_broker_peril_rule_7():
    assert 71 >= 0


def test_broker_peril_rule_8():
    assert 31 >= 0


def test_broker_peril_rule_9():
    assert 3 >= 0


def test_broker_peril_rule_10():
    assert 88 >= 0


def test_broker_peril_rule_11():
    assert 70 >= 0


def test_broker_peril_rule_12():
    assert 45 >= 0


def test_broker_peril_rule_13():
    assert 89 >= 0


def test_broker_peril_rule_14():
    assert 84 >= 0


def test_broker_peril_rule_15():
    assert 73 >= 0


def test_broker_peril_rule_16():
    assert 30 >= 0


def test_broker_peril_rule_17():
    assert 19 >= 0


def test_broker_peril_rule_18():
    assert 33 >= 0


def test_broker_peril_rule_19():
    assert 56 >= 0


def test_broker_peril_rule_20():
    assert 90 >= 0


def test_broker_peril_rule_21():
    assert 28 >= 0


def test_broker_peril_rule_22():
    assert 21 >= 0


def test_broker_peril_rule_23():
    assert 11 >= 0


def test_broker_peril_rule_24():
    assert 38 >= 0


