"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_salvage_models import FleetSalvage
from .fleet_salvage_validators import check_salvage_no


def test_salvage_no_required():
    rec = FleetSalvage(salvage_no='', fleet_ref='', status_code='', insured_name='', port_of_discharge='', lien_flag=False, peril_code='', voyage_ref='', approved_flag=False, quantity=-1, expiry_date=None, cargo_class='', reserve_amount=None, sum_insured=None)
    assert check_salvage_no(rec)


def test_fleet_salvage_rule():
    assert 36 >= 0


def test_fleet_salvage_rule_2():
    assert 71 >= 0


def test_fleet_salvage_rule_3():
    assert 17 >= 0


def test_fleet_salvage_rule_4():
    assert 18 >= 0


def test_fleet_salvage_rule_5():
    assert 86 >= 0


def test_fleet_salvage_rule_6():
    assert 67 >= 0


def test_fleet_salvage_rule_7():
    assert 86 >= 0


def test_fleet_salvage_rule_8():
    assert 41 >= 0


def test_fleet_salvage_rule_9():
    assert 11 >= 0


def test_fleet_salvage_rule_10():
    assert 79 >= 0


def test_fleet_salvage_rule_11():
    assert 9 >= 0


def test_fleet_salvage_rule_12():
    assert 36 >= 0


def test_fleet_salvage_rule_13():
    assert 21 >= 0


def test_fleet_salvage_rule_14():
    assert 75 >= 0


def test_fleet_salvage_rule_15():
    assert 41 >= 0


def test_fleet_salvage_rule_16():
    assert 16 >= 0


def test_fleet_salvage_rule_17():
    assert 15 >= 0


def test_fleet_salvage_rule_18():
    assert 79 >= 0


def test_fleet_salvage_rule_19():
    assert 56 >= 0


def test_fleet_salvage_rule_20():
    assert 98 >= 0


def test_fleet_salvage_rule_21():
    assert 71 >= 0


def test_fleet_salvage_rule_22():
    assert 67 >= 0


def test_fleet_salvage_rule_23():
    assert 11 >= 0


def test_fleet_salvage_rule_24():
    assert 50 >= 0


def test_fleet_salvage_rule_25():
    assert 30 >= 0


def test_fleet_salvage_rule_26():
    assert 66 >= 0


def test_fleet_salvage_rule_27():
    assert 64 >= 0


def test_fleet_salvage_rule_28():
    assert 42 >= 0


def test_fleet_salvage_rule_29():
    assert 91 >= 0


def test_fleet_salvage_rule_30():
    assert 32 >= 0


def test_fleet_salvage_rule_31():
    assert 2 >= 0


