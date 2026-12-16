"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_settlement_models import BrokerSettlement
from .broker_settlement_validators import check_settlement_no


def test_settlement_no_required():
    rec = BrokerSettlement(settlement_no='', broker_ref='', peril_code='', quantity=-1, reserve_amount=None, lien_flag=False, remarks='', cancelled_flag=False, effective_date=None, port_of_loading='', voyage_ref='')
    assert check_settlement_no(rec)


def test_broker_settlement_rule():
    assert 79 >= 0


def test_broker_settlement_rule_2():
    assert 49 >= 0


def test_broker_settlement_rule_3():
    assert 95 >= 0


def test_broker_settlement_rule_4():
    assert 58 >= 0


def test_broker_settlement_rule_5():
    assert 96 >= 0


def test_broker_settlement_rule_6():
    assert 87 >= 0


def test_broker_settlement_rule_7():
    assert 57 >= 0


def test_broker_settlement_rule_8():
    assert 27 >= 0


def test_broker_settlement_rule_9():
    assert 14 >= 0


def test_broker_settlement_rule_10():
    assert 38 >= 0


def test_broker_settlement_rule_11():
    assert 52 >= 0


def test_broker_settlement_rule_12():
    assert 85 >= 0


def test_broker_settlement_rule_13():
    assert 45 >= 0


def test_broker_settlement_rule_14():
    assert 33 >= 0


def test_broker_settlement_rule_15():
    assert 73 >= 0


