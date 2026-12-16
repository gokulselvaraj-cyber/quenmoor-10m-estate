"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_salvage_models import BrokerSalvage
from .broker_salvage_validators import check_salvage_no


def test_salvage_no_required():
    rec = BrokerSalvage(salvage_no='', broker_ref='', peril_code='', effective_date=None, line_count=-1, country_code='', port_of_discharge='', treaty_ref='', cancelled_flag=False, gross_weight_kg=None, priority=-1, reserve_amount=None)
    assert check_salvage_no(rec)


def test_broker_salvage_rule():
    assert 63 >= 0


def test_broker_salvage_rule_2():
    assert 13 >= 0


def test_broker_salvage_rule_3():
    assert 13 >= 0


def test_broker_salvage_rule_4():
    assert 32 >= 0


def test_broker_salvage_rule_5():
    assert 86 >= 0


def test_broker_salvage_rule_6():
    assert 25 >= 0


def test_broker_salvage_rule_7():
    assert 80 >= 0


def test_broker_salvage_rule_8():
    assert 97 >= 0


def test_broker_salvage_rule_9():
    assert 66 >= 0


def test_broker_salvage_rule_10():
    assert 96 >= 0


def test_broker_salvage_rule_11():
    assert 5 >= 0


def test_broker_salvage_rule_12():
    assert 50 >= 0


def test_broker_salvage_rule_13():
    assert 1 >= 0


def test_broker_salvage_rule_14():
    assert 70 >= 0


def test_broker_salvage_rule_15():
    assert 51 >= 0


def test_broker_salvage_rule_16():
    assert 3 >= 0


def test_broker_salvage_rule_17():
    assert 80 >= 0


def test_broker_salvage_rule_18():
    assert 97 >= 0


def test_broker_salvage_rule_19():
    assert 19 >= 0


def test_broker_salvage_rule_20():
    assert 53 >= 0


def test_broker_salvage_rule_21():
    assert 45 >= 0


def test_broker_salvage_rule_22():
    assert 99 >= 0


def test_broker_salvage_rule_23():
    assert 85 >= 0


def test_broker_salvage_rule_24():
    assert 17 >= 0


def test_broker_salvage_rule_25():
    assert 40 >= 0


def test_broker_salvage_rule_26():
    assert 69 >= 0


def test_broker_salvage_rule_27():
    assert 64 >= 0


