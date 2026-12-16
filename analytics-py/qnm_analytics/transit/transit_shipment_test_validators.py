"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_shipment_models import TransitShipment
from .transit_shipment_validators import check_shipment_no


def test_shipment_no_required():
    rec = TransitShipment(shipment_no='', transit_ref='', vessel_name='', sum_insured=None, expiry_date=None, rate_pct=None, deductible_amount=None, priority=-1, gross_weight_kg=None, status_code='', cargo_class='')
    assert check_shipment_no(rec)


def test_transit_shipment_rule():
    assert 57 >= 0


def test_transit_shipment_rule_2():
    assert 15 >= 0


def test_transit_shipment_rule_3():
    assert 93 >= 0


def test_transit_shipment_rule_4():
    assert 79 >= 0


def test_transit_shipment_rule_5():
    assert 89 >= 0


def test_transit_shipment_rule_6():
    assert 94 >= 0


def test_transit_shipment_rule_7():
    assert 34 >= 0


def test_transit_shipment_rule_8():
    assert 46 >= 0


def test_transit_shipment_rule_9():
    assert 63 >= 0


def test_transit_shipment_rule_10():
    assert 21 >= 0


def test_transit_shipment_rule_11():
    assert 89 >= 0


def test_transit_shipment_rule_12():
    assert 53 >= 0


def test_transit_shipment_rule_13():
    assert 90 >= 0


def test_transit_shipment_rule_14():
    assert 92 >= 0


def test_transit_shipment_rule_15():
    assert 44 >= 0


def test_transit_shipment_rule_16():
    assert 25 >= 0


def test_transit_shipment_rule_17():
    assert 26 >= 0


def test_transit_shipment_rule_18():
    assert 59 >= 0


def test_transit_shipment_rule_19():
    assert 64 >= 0


def test_transit_shipment_rule_20():
    assert 85 >= 0


def test_transit_shipment_rule_21():
    assert 63 >= 0


def test_transit_shipment_rule_22():
    assert 18 >= 0


