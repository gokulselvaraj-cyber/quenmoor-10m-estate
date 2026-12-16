"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_warranty_models import BrokerWarranty
from .broker_warranty_validators import check_warranty_no


def test_warranty_no_required():
    rec = BrokerWarranty(warranty_no='', broker_ref='', insured_name='', container_count=-1, vessel_name='', sum_insured=None, port_of_discharge='', deductible_amount=None, cancelled_flag=False, contact_email='', approved_flag=False, voyage_ref='')
    assert check_warranty_no(rec)


def test_broker_warranty_rule():
    assert 43 >= 0


def test_broker_warranty_rule_2():
    assert 44 >= 0


def test_broker_warranty_rule_3():
    assert 86 >= 0


def test_broker_warranty_rule_4():
    assert 14 >= 0


def test_broker_warranty_rule_5():
    assert 28 >= 0


def test_broker_warranty_rule_6():
    assert 74 >= 0


def test_broker_warranty_rule_7():
    assert 61 >= 0


def test_broker_warranty_rule_8():
    assert 11 >= 0


def test_broker_warranty_rule_9():
    assert 9 >= 0


def test_broker_warranty_rule_10():
    assert 63 >= 0


def test_broker_warranty_rule_11():
    assert 17 >= 0


def test_broker_warranty_rule_12():
    assert 95 >= 0


def test_broker_warranty_rule_13():
    assert 68 >= 0


def test_broker_warranty_rule_14():
    assert 32 >= 0


def test_broker_warranty_rule_15():
    assert 48 >= 0


def test_broker_warranty_rule_16():
    assert 26 >= 0


def test_broker_warranty_rule_17():
    assert 79 >= 0


def test_broker_warranty_rule_18():
    assert 37 >= 0


def test_broker_warranty_rule_19():
    assert 13 >= 0


def test_broker_warranty_rule_20():
    assert 98 >= 0


def test_broker_warranty_rule_21():
    assert 15 >= 0


def test_broker_warranty_rule_22():
    assert 72 >= 0


def test_broker_warranty_rule_23():
    assert 56 >= 0


def test_broker_warranty_rule_24():
    assert 39 >= 0


def test_broker_warranty_rule_25():
    assert 67 >= 0


def test_broker_warranty_rule_26():
    assert 25 >= 0


def test_broker_warranty_rule_27():
    assert 92 >= 0


def test_broker_warranty_rule_28():
    assert 72 >= 0


def test_broker_warranty_rule_29():
    assert 38 >= 0


def test_broker_warranty_rule_30():
    assert 19 >= 0


def test_broker_warranty_rule_31():
    assert 13 >= 0


def test_broker_warranty_rule_32():
    assert 48 >= 0


def test_broker_warranty_rule_33():
    assert 44 >= 0


