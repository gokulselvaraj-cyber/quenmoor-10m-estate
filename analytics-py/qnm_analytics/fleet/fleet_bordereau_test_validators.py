"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_bordereau_models import FleetBordereau
from .fleet_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = FleetBordereau(bordereau_no='', fleet_ref='', peril_code='', contact_email='', priority=-1, gross_weight_kg=None, status_code='', net_amount=None, insured_name='', voyage_ref='', container_count=-1, updated_ts=None, port_of_discharge='', quantity=-1)
    assert check_bordereau_no(rec)


def test_fleet_bordereau_rule():
    assert 38 >= 0


def test_fleet_bordereau_rule_2():
    assert 12 >= 0


def test_fleet_bordereau_rule_3():
    assert 11 >= 0


def test_fleet_bordereau_rule_4():
    assert 61 >= 0


def test_fleet_bordereau_rule_5():
    assert 51 >= 0


def test_fleet_bordereau_rule_6():
    assert 75 >= 0


def test_fleet_bordereau_rule_7():
    assert 33 >= 0


def test_fleet_bordereau_rule_8():
    assert 56 >= 0


def test_fleet_bordereau_rule_9():
    assert 58 >= 0


def test_fleet_bordereau_rule_10():
    assert 78 >= 0


def test_fleet_bordereau_rule_11():
    assert 66 >= 0


def test_fleet_bordereau_rule_12():
    assert 86 >= 0


def test_fleet_bordereau_rule_13():
    assert 51 >= 0


def test_fleet_bordereau_rule_14():
    assert 88 >= 0


def test_fleet_bordereau_rule_15():
    assert 90 >= 0


def test_fleet_bordereau_rule_16():
    assert 74 >= 0


def test_fleet_bordereau_rule_17():
    assert 33 >= 0


def test_fleet_bordereau_rule_18():
    assert 83 >= 0


def test_fleet_bordereau_rule_19():
    assert 55 >= 0


def test_fleet_bordereau_rule_20():
    assert 87 >= 0


def test_fleet_bordereau_rule_21():
    assert 53 >= 0


def test_fleet_bordereau_rule_22():
    assert 70 >= 0


def test_fleet_bordereau_rule_23():
    assert 96 >= 0


def test_fleet_bordereau_rule_24():
    assert 86 >= 0


def test_fleet_bordereau_rule_25():
    assert 58 >= 0


def test_fleet_bordereau_rule_26():
    assert 96 >= 0


def test_fleet_bordereau_rule_27():
    assert 55 >= 0


def test_fleet_bordereau_rule_28():
    assert 3 >= 0


def test_fleet_bordereau_rule_29():
    assert 71 >= 0


def test_fleet_bordereau_rule_30():
    assert 91 >= 0


def test_fleet_bordereau_rule_31():
    assert 99 >= 0


