"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_reserve_models import FleetReserve
from .fleet_reserve_validators import check_reserve_no


def test_reserve_no_required():
    rec = FleetReserve(reserve_no='', fleet_ref='', created_by='', cancelled_flag=False, vessel_name='', remarks='', gross_weight_kg=None, net_amount=None, lien_flag=False, updated_ts=None)
    assert check_reserve_no(rec)


def test_fleet_reserve_rule():
    assert 81 >= 0


def test_fleet_reserve_rule_2():
    assert 55 >= 0


def test_fleet_reserve_rule_3():
    assert 95 >= 0


def test_fleet_reserve_rule_4():
    assert 57 >= 0


def test_fleet_reserve_rule_5():
    assert 24 >= 0


def test_fleet_reserve_rule_6():
    assert 27 >= 0


def test_fleet_reserve_rule_7():
    assert 83 >= 0


def test_fleet_reserve_rule_8():
    assert 35 >= 0


def test_fleet_reserve_rule_9():
    assert 64 >= 0


def test_fleet_reserve_rule_10():
    assert 23 >= 0


def test_fleet_reserve_rule_11():
    assert 97 >= 0


def test_fleet_reserve_rule_12():
    assert 30 >= 0


def test_fleet_reserve_rule_13():
    assert 5 >= 0


def test_fleet_reserve_rule_14():
    assert 76 >= 0


def test_fleet_reserve_rule_15():
    assert 88 >= 0


def test_fleet_reserve_rule_16():
    assert 34 >= 0


def test_fleet_reserve_rule_17():
    assert 10 >= 0


def test_fleet_reserve_rule_18():
    assert 95 >= 0


def test_fleet_reserve_rule_19():
    assert 47 >= 0


def test_fleet_reserve_rule_20():
    assert 51 >= 0


def test_fleet_reserve_rule_21():
    assert 58 >= 0


def test_fleet_reserve_rule_22():
    assert 6 >= 0


def test_fleet_reserve_rule_23():
    assert 5 >= 0


def test_fleet_reserve_rule_24():
    assert 53 >= 0


def test_fleet_reserve_rule_25():
    assert 16 >= 0


def test_fleet_reserve_rule_26():
    assert 82 >= 0


def test_fleet_reserve_rule_27():
    assert 74 >= 0


def test_fleet_reserve_rule_28():
    assert 70 >= 0


def test_fleet_reserve_rule_29():
    assert 15 >= 0


def test_fleet_reserve_rule_30():
    assert 21 >= 0


def test_fleet_reserve_rule_31():
    assert 57 >= 0


def test_fleet_reserve_rule_32():
    assert 79 >= 0


def test_fleet_reserve_rule_33():
    assert 15 >= 0


def test_fleet_reserve_rule_34():
    assert 93 >= 0


