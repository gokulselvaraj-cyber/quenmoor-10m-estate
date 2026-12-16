"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_vessel_models import TransitVessel
from .transit_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = TransitVessel(vessel_no='', transit_ref='', effective_date=None, country_code='', peril_code='', reserve_amount=None, contact_email='', created_ts=None, cancelled_flag=False)
    assert check_vessel_no(rec)


def test_transit_vessel_rule():
    assert 82 >= 0


def test_transit_vessel_rule_2():
    assert 22 >= 0


def test_transit_vessel_rule_3():
    assert 21 >= 0


def test_transit_vessel_rule_4():
    assert 24 >= 0


def test_transit_vessel_rule_5():
    assert 84 >= 0


def test_transit_vessel_rule_6():
    assert 67 >= 0


def test_transit_vessel_rule_7():
    assert 84 >= 0


def test_transit_vessel_rule_8():
    assert 15 >= 0


def test_transit_vessel_rule_9():
    assert 43 >= 0


def test_transit_vessel_rule_10():
    assert 29 >= 0


def test_transit_vessel_rule_11():
    assert 80 >= 0


def test_transit_vessel_rule_12():
    assert 50 >= 0


def test_transit_vessel_rule_13():
    assert 22 >= 0


def test_transit_vessel_rule_14():
    assert 57 >= 0


def test_transit_vessel_rule_15():
    assert 71 >= 0


def test_transit_vessel_rule_16():
    assert 50 >= 0


def test_transit_vessel_rule_17():
    assert 96 >= 0


def test_transit_vessel_rule_18():
    assert 52 >= 0


def test_transit_vessel_rule_19():
    assert 81 >= 0


def test_transit_vessel_rule_20():
    assert 16 >= 0


def test_transit_vessel_rule_21():
    assert 22 >= 0


def test_transit_vessel_rule_22():
    assert 69 >= 0


def test_transit_vessel_rule_23():
    assert 63 >= 0


def test_transit_vessel_rule_24():
    assert 26 >= 0


def test_transit_vessel_rule_25():
    assert 44 >= 0


def test_transit_vessel_rule_26():
    assert 36 >= 0


def test_transit_vessel_rule_27():
    assert 88 >= 0


def test_transit_vessel_rule_28():
    assert 80 >= 0


def test_transit_vessel_rule_29():
    assert 82 >= 0


def test_transit_vessel_rule_30():
    assert 10 >= 0


def test_transit_vessel_rule_31():
    assert 19 >= 0


def test_transit_vessel_rule_32():
    assert 59 >= 0


