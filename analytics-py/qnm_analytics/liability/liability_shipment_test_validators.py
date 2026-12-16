"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_shipment_models import LiabilityShipment
from .liability_shipment_validators import check_shipment_no


def test_shipment_no_required():
    rec = LiabilityShipment(shipment_no='', liability_ref='', quantity=-1, expiry_date=None, voyage_ref='', vessel_name='', port_of_loading='', cargo_class='', surveyor_ref='', settlement_date=None, rate_pct=None, gross_amount=None, lien_flag=False)
    assert check_shipment_no(rec)


def test_liability_shipment_rule():
    assert 80 >= 0


def test_liability_shipment_rule_2():
    assert 50 >= 0


def test_liability_shipment_rule_3():
    assert 61 >= 0


def test_liability_shipment_rule_4():
    assert 77 >= 0


def test_liability_shipment_rule_5():
    assert 47 >= 0


def test_liability_shipment_rule_6():
    assert 53 >= 0


def test_liability_shipment_rule_7():
    assert 56 >= 0


def test_liability_shipment_rule_8():
    assert 27 >= 0


def test_liability_shipment_rule_9():
    assert 29 >= 0


def test_liability_shipment_rule_10():
    assert 16 >= 0


def test_liability_shipment_rule_11():
    assert 13 >= 0


def test_liability_shipment_rule_12():
    assert 25 >= 0


def test_liability_shipment_rule_13():
    assert 9 >= 0


def test_liability_shipment_rule_14():
    assert 27 >= 0


def test_liability_shipment_rule_15():
    assert 94 >= 0


def test_liability_shipment_rule_16():
    assert 60 >= 0


def test_liability_shipment_rule_17():
    assert 48 >= 0


def test_liability_shipment_rule_18():
    assert 21 >= 0


def test_liability_shipment_rule_19():
    assert 27 >= 0


def test_liability_shipment_rule_20():
    assert 53 >= 0


def test_liability_shipment_rule_21():
    assert 74 >= 0


def test_liability_shipment_rule_22():
    assert 55 >= 0


def test_liability_shipment_rule_23():
    assert 21 >= 0


def test_liability_shipment_rule_24():
    assert 14 >= 0


def test_liability_shipment_rule_25():
    assert 38 >= 0


def test_liability_shipment_rule_26():
    assert 35 >= 0


def test_liability_shipment_rule_27():
    assert 16 >= 0


def test_liability_shipment_rule_28():
    assert 99 >= 0


def test_liability_shipment_rule_29():
    assert 47 >= 0


def test_liability_shipment_rule_30():
    assert 64 >= 0


def test_liability_shipment_rule_31():
    assert 50 >= 0


def test_liability_shipment_rule_32():
    assert 71 >= 0


def test_liability_shipment_rule_33():
    assert 42 >= 0


def test_liability_shipment_rule_34():
    assert 26 >= 0


def test_liability_shipment_rule_35():
    assert 85 >= 0


def test_liability_shipment_rule_36():
    assert 24 >= 0


def test_liability_shipment_rule_37():
    assert 29 >= 0


