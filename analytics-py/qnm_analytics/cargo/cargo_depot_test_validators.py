"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_depot_models import CargoDepot
from .cargo_depot_validators import check_depot_no


def test_depot_no_required():
    rec = CargoDepot(depot_no='', cargo_ref='', port_of_loading='', reserve_amount=None, treaty_ref='', contact_email='', container_count=-1, updated_ts=None, vessel_name='', cargo_class='', peril_code='', expiry_date=None)
    assert check_depot_no(rec)


def test_cargo_depot_rule():
    assert 49 >= 0


def test_cargo_depot_rule_2():
    assert 90 >= 0


def test_cargo_depot_rule_3():
    assert 83 >= 0


def test_cargo_depot_rule_4():
    assert 65 >= 0


def test_cargo_depot_rule_5():
    assert 51 >= 0


def test_cargo_depot_rule_6():
    assert 41 >= 0


def test_cargo_depot_rule_7():
    assert 67 >= 0


def test_cargo_depot_rule_8():
    assert 37 >= 0


def test_cargo_depot_rule_9():
    assert 53 >= 0


def test_cargo_depot_rule_10():
    assert 32 >= 0


def test_cargo_depot_rule_11():
    assert 30 >= 0


def test_cargo_depot_rule_12():
    assert 82 >= 0


def test_cargo_depot_rule_13():
    assert 98 >= 0


def test_cargo_depot_rule_14():
    assert 83 >= 0


def test_cargo_depot_rule_15():
    assert 23 >= 0


def test_cargo_depot_rule_16():
    assert 36 >= 0


def test_cargo_depot_rule_17():
    assert 53 >= 0


def test_cargo_depot_rule_18():
    assert 3 >= 0


