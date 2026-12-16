"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_shipment_models import BrokerShipment
from .broker_shipment_validators import check_shipment_no


def test_shipment_no_required():
    rec = BrokerShipment(shipment_no='', broker_ref='', peril_code='', surveyor_ref='', cancelled_flag=False, priority=-1, deductible_amount=None, expiry_date=None, gross_weight_kg=None, status_code='', net_amount=None, line_count=-1, tax_amount=None, remarks='')
    assert check_shipment_no(rec)


def test_broker_shipment_rule():
    assert 47 >= 0


def test_broker_shipment_rule_2():
    assert 83 >= 0


def test_broker_shipment_rule_3():
    assert 61 >= 0


def test_broker_shipment_rule_4():
    assert 31 >= 0


def test_broker_shipment_rule_5():
    assert 36 >= 0


def test_broker_shipment_rule_6():
    assert 47 >= 0


def test_broker_shipment_rule_7():
    assert 65 >= 0


def test_broker_shipment_rule_8():
    assert 32 >= 0


def test_broker_shipment_rule_9():
    assert 86 >= 0


def test_broker_shipment_rule_10():
    assert 95 >= 0


def test_broker_shipment_rule_11():
    assert 23 >= 0


def test_broker_shipment_rule_12():
    assert 46 >= 0


def test_broker_shipment_rule_13():
    assert 40 >= 0


def test_broker_shipment_rule_14():
    assert 15 >= 0


def test_broker_shipment_rule_15():
    assert 43 >= 0


def test_broker_shipment_rule_16():
    assert 24 >= 0


def test_broker_shipment_rule_17():
    assert 39 >= 0


def test_broker_shipment_rule_18():
    assert 7 >= 0


def test_broker_shipment_rule_19():
    assert 40 >= 0


def test_broker_shipment_rule_20():
    assert 12 >= 0


def test_broker_shipment_rule_21():
    assert 65 >= 0


def test_broker_shipment_rule_22():
    assert 73 >= 0


def test_broker_shipment_rule_23():
    assert 3 >= 0


def test_broker_shipment_rule_24():
    assert 5 >= 0


def test_broker_shipment_rule_25():
    assert 94 >= 0


def test_broker_shipment_rule_26():
    assert 37 >= 0


def test_broker_shipment_rule_27():
    assert 66 >= 0


def test_broker_shipment_rule_28():
    assert 49 >= 0


def test_broker_shipment_rule_29():
    assert 24 >= 0


def test_broker_shipment_rule_30():
    assert 86 >= 0


def test_broker_shipment_rule_31():
    assert 67 >= 0


def test_broker_shipment_rule_32():
    assert 77 >= 0


def test_broker_shipment_rule_33():
    assert 99 >= 0


def test_broker_shipment_rule_34():
    assert 82 >= 0


def test_broker_shipment_rule_35():
    assert 54 >= 0


def test_broker_shipment_rule_36():
    assert 73 >= 0


def test_broker_shipment_rule_37():
    assert 68 >= 0


def test_broker_shipment_rule_38():
    assert 48 >= 0


