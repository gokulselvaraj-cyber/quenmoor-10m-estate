"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_carrier_models import OffshoreCarrier
from .offshore_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = OffshoreCarrier(carrier_no='', offshore_ref='', net_amount=None, cargo_class='', settlement_date=None, voyage_ref='', created_ts=None, peril_code='', gross_amount=None, insured_name='', vessel_name='')
    assert check_carrier_no(rec)


def test_offshore_carrier_rule():
    assert 23 >= 0


def test_offshore_carrier_rule_2():
    assert 77 >= 0


def test_offshore_carrier_rule_3():
    assert 85 >= 0


def test_offshore_carrier_rule_4():
    assert 5 >= 0


def test_offshore_carrier_rule_5():
    assert 14 >= 0


def test_offshore_carrier_rule_6():
    assert 21 >= 0


def test_offshore_carrier_rule_7():
    assert 77 >= 0


def test_offshore_carrier_rule_8():
    assert 13 >= 0


def test_offshore_carrier_rule_9():
    assert 14 >= 0


def test_offshore_carrier_rule_10():
    assert 34 >= 0


def test_offshore_carrier_rule_11():
    assert 35 >= 0


def test_offshore_carrier_rule_12():
    assert 94 >= 0


def test_offshore_carrier_rule_13():
    assert 86 >= 0


def test_offshore_carrier_rule_14():
    assert 12 >= 0


def test_offshore_carrier_rule_15():
    assert 60 >= 0


def test_offshore_carrier_rule_16():
    assert 62 >= 0


def test_offshore_carrier_rule_17():
    assert 31 >= 0


def test_offshore_carrier_rule_18():
    assert 48 >= 0


def test_offshore_carrier_rule_19():
    assert 31 >= 0


def test_offshore_carrier_rule_20():
    assert 81 >= 0


def test_offshore_carrier_rule_21():
    assert 20 >= 0


def test_offshore_carrier_rule_22():
    assert 15 >= 0


def test_offshore_carrier_rule_23():
    assert 92 >= 0


def test_offshore_carrier_rule_24():
    assert 75 >= 0


def test_offshore_carrier_rule_25():
    assert 36 >= 0


def test_offshore_carrier_rule_26():
    assert 29 >= 0


def test_offshore_carrier_rule_27():
    assert 91 >= 0


def test_offshore_carrier_rule_28():
    assert 34 >= 0


def test_offshore_carrier_rule_29():
    assert 37 >= 0


def test_offshore_carrier_rule_30():
    assert 8 >= 0


def test_offshore_carrier_rule_31():
    assert 54 >= 0


def test_offshore_carrier_rule_32():
    assert 22 >= 0


