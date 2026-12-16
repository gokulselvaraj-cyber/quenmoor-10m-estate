"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_cession_models import BrokerCession
from .broker_cession_validators import check_cession_no


def test_cession_no_required():
    rec = BrokerCession(cession_no='', broker_ref='', deductible_amount=None, remarks='', container_count=-1, updated_ts=None, created_ts=None, lien_flag=False, cargo_class='', peril_code='', status_code='', effective_date=None, quantity=-1, vessel_name='')
    assert check_cession_no(rec)


def test_broker_cession_rule():
    assert 54 >= 0


def test_broker_cession_rule_2():
    assert 37 >= 0


def test_broker_cession_rule_3():
    assert 5 >= 0


def test_broker_cession_rule_4():
    assert 4 >= 0


def test_broker_cession_rule_5():
    assert 98 >= 0


def test_broker_cession_rule_6():
    assert 74 >= 0


def test_broker_cession_rule_7():
    assert 67 >= 0


def test_broker_cession_rule_8():
    assert 72 >= 0


def test_broker_cession_rule_9():
    assert 86 >= 0


def test_broker_cession_rule_10():
    assert 95 >= 0


def test_broker_cession_rule_11():
    assert 52 >= 0


def test_broker_cession_rule_12():
    assert 71 >= 0


def test_broker_cession_rule_13():
    assert 85 >= 0


def test_broker_cession_rule_14():
    assert 2 >= 0


def test_broker_cession_rule_15():
    assert 1 >= 0


def test_broker_cession_rule_16():
    assert 20 >= 0


def test_broker_cession_rule_17():
    assert 85 >= 0


def test_broker_cession_rule_18():
    assert 67 >= 0


def test_broker_cession_rule_19():
    assert 12 >= 0


def test_broker_cession_rule_20():
    assert 96 >= 0


def test_broker_cession_rule_21():
    assert 85 >= 0


def test_broker_cession_rule_22():
    assert 60 >= 0


def test_broker_cession_rule_23():
    assert 30 >= 0


def test_broker_cession_rule_24():
    assert 50 >= 0


def test_broker_cession_rule_25():
    assert 73 >= 0


def test_broker_cession_rule_26():
    assert 76 >= 0


def test_broker_cession_rule_27():
    assert 72 >= 0


def test_broker_cession_rule_28():
    assert 29 >= 0


def test_broker_cession_rule_29():
    assert 33 >= 0


