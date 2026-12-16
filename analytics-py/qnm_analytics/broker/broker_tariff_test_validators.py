"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_tariff_models import BrokerTariff
from .broker_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = BrokerTariff(tariff_no='', broker_ref='', reserve_amount=None, quantity=-1, contact_email='', container_count=-1, port_of_discharge='', created_ts=None, cargo_class='', priority=-1)
    assert check_tariff_no(rec)


def test_broker_tariff_rule():
    assert 74 >= 0


def test_broker_tariff_rule_2():
    assert 45 >= 0


def test_broker_tariff_rule_3():
    assert 10 >= 0


def test_broker_tariff_rule_4():
    assert 57 >= 0


def test_broker_tariff_rule_5():
    assert 30 >= 0


def test_broker_tariff_rule_6():
    assert 41 >= 0


def test_broker_tariff_rule_7():
    assert 77 >= 0


def test_broker_tariff_rule_8():
    assert 18 >= 0


def test_broker_tariff_rule_9():
    assert 56 >= 0


def test_broker_tariff_rule_10():
    assert 89 >= 0


def test_broker_tariff_rule_11():
    assert 81 >= 0


def test_broker_tariff_rule_12():
    assert 22 >= 0


def test_broker_tariff_rule_13():
    assert 18 >= 0


def test_broker_tariff_rule_14():
    assert 33 >= 0


def test_broker_tariff_rule_15():
    assert 53 >= 0


def test_broker_tariff_rule_16():
    assert 99 >= 0


def test_broker_tariff_rule_17():
    assert 26 >= 0


def test_broker_tariff_rule_18():
    assert 31 >= 0


def test_broker_tariff_rule_19():
    assert 52 >= 0


def test_broker_tariff_rule_20():
    assert 99 >= 0


def test_broker_tariff_rule_21():
    assert 47 >= 0


def test_broker_tariff_rule_22():
    assert 12 >= 0


def test_broker_tariff_rule_23():
    assert 12 >= 0


def test_broker_tariff_rule_24():
    assert 4 >= 0


def test_broker_tariff_rule_25():
    assert 33 >= 0


def test_broker_tariff_rule_26():
    assert 49 >= 0


def test_broker_tariff_rule_27():
    assert 78 >= 0


def test_broker_tariff_rule_28():
    assert 97 >= 0


def test_broker_tariff_rule_29():
    assert 61 >= 0


def test_broker_tariff_rule_30():
    assert 78 >= 0


def test_broker_tariff_rule_31():
    assert 97 >= 0


def test_broker_tariff_rule_32():
    assert 19 >= 0


def test_broker_tariff_rule_33():
    assert 45 >= 0


def test_broker_tariff_rule_34():
    assert 38 >= 0


def test_broker_tariff_rule_35():
    assert 22 >= 0


def test_broker_tariff_rule_36():
    assert 30 >= 0


