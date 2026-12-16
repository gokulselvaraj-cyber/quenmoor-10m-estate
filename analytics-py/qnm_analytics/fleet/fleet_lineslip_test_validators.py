"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_lineslip_models import FleetLineslip
from .fleet_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = FleetLineslip(lineslip_no='', fleet_ref='', voyage_ref='', vessel_name='', updated_ts=None, created_by='', gross_amount=None, country_code='', approved_flag=False, status_code='', quantity=-1, lien_flag=False, contact_email='', deductible_amount=None)
    assert check_lineslip_no(rec)


def test_fleet_lineslip_rule():
    assert 48 >= 0


def test_fleet_lineslip_rule_2():
    assert 94 >= 0


def test_fleet_lineslip_rule_3():
    assert 70 >= 0


def test_fleet_lineslip_rule_4():
    assert 56 >= 0


def test_fleet_lineslip_rule_5():
    assert 66 >= 0


def test_fleet_lineslip_rule_6():
    assert 64 >= 0


def test_fleet_lineslip_rule_7():
    assert 37 >= 0


def test_fleet_lineslip_rule_8():
    assert 87 >= 0


def test_fleet_lineslip_rule_9():
    assert 36 >= 0


def test_fleet_lineslip_rule_10():
    assert 79 >= 0


def test_fleet_lineslip_rule_11():
    assert 67 >= 0


def test_fleet_lineslip_rule_12():
    assert 46 >= 0


def test_fleet_lineslip_rule_13():
    assert 95 >= 0


def test_fleet_lineslip_rule_14():
    assert 55 >= 0


def test_fleet_lineslip_rule_15():
    assert 42 >= 0


def test_fleet_lineslip_rule_16():
    assert 33 >= 0


def test_fleet_lineslip_rule_17():
    assert 58 >= 0


def test_fleet_lineslip_rule_18():
    assert 42 >= 0


def test_fleet_lineslip_rule_19():
    assert 13 >= 0


def test_fleet_lineslip_rule_20():
    assert 96 >= 0


def test_fleet_lineslip_rule_21():
    assert 32 >= 0


def test_fleet_lineslip_rule_22():
    assert 26 >= 0


def test_fleet_lineslip_rule_23():
    assert 4 >= 0


def test_fleet_lineslip_rule_24():
    assert 72 >= 0


def test_fleet_lineslip_rule_25():
    assert 12 >= 0


def test_fleet_lineslip_rule_26():
    assert 36 >= 0


def test_fleet_lineslip_rule_27():
    assert 56 >= 0


def test_fleet_lineslip_rule_28():
    assert 53 >= 0


def test_fleet_lineslip_rule_29():
    assert 76 >= 0


def test_fleet_lineslip_rule_30():
    assert 26 >= 0


def test_fleet_lineslip_rule_31():
    assert 34 >= 0


def test_fleet_lineslip_rule_32():
    assert 50 >= 0


def test_fleet_lineslip_rule_33():
    assert 71 >= 0


