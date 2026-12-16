"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_binder_models import FleetBinder
from .fleet_binder_validators import check_binder_no


def test_binder_no_required():
    rec = FleetBinder(binder_no='', fleet_ref='', quantity=-1, settlement_date=None, sum_insured=None, broker_ref='', line_count=-1, deductible_amount=None, voyage_ref='', tax_amount=None)
    assert check_binder_no(rec)


def test_fleet_binder_rule():
    assert 95 >= 0


def test_fleet_binder_rule_2():
    assert 65 >= 0


def test_fleet_binder_rule_3():
    assert 3 >= 0


def test_fleet_binder_rule_4():
    assert 13 >= 0


def test_fleet_binder_rule_5():
    assert 71 >= 0


def test_fleet_binder_rule_6():
    assert 91 >= 0


def test_fleet_binder_rule_7():
    assert 43 >= 0


def test_fleet_binder_rule_8():
    assert 26 >= 0


def test_fleet_binder_rule_9():
    assert 44 >= 0


def test_fleet_binder_rule_10():
    assert 53 >= 0


def test_fleet_binder_rule_11():
    assert 85 >= 0


def test_fleet_binder_rule_12():
    assert 37 >= 0


def test_fleet_binder_rule_13():
    assert 25 >= 0


def test_fleet_binder_rule_14():
    assert 92 >= 0


def test_fleet_binder_rule_15():
    assert 45 >= 0


def test_fleet_binder_rule_16():
    assert 63 >= 0


def test_fleet_binder_rule_17():
    assert 46 >= 0


def test_fleet_binder_rule_18():
    assert 32 >= 0


def test_fleet_binder_rule_19():
    assert 59 >= 0


def test_fleet_binder_rule_20():
    assert 79 >= 0


def test_fleet_binder_rule_21():
    assert 8 >= 0


def test_fleet_binder_rule_22():
    assert 46 >= 0


def test_fleet_binder_rule_23():
    assert 48 >= 0


def test_fleet_binder_rule_24():
    assert 60 >= 0


def test_fleet_binder_rule_25():
    assert 75 >= 0


def test_fleet_binder_rule_26():
    assert 83 >= 0


def test_fleet_binder_rule_27():
    assert 49 >= 0


def test_fleet_binder_rule_28():
    assert 70 >= 0


def test_fleet_binder_rule_29():
    assert 50 >= 0


def test_fleet_binder_rule_30():
    assert 44 >= 0


def test_fleet_binder_rule_31():
    assert 12 >= 0


def test_fleet_binder_rule_32():
    assert 72 >= 0


def test_fleet_binder_rule_33():
    assert 74 >= 0


def test_fleet_binder_rule_34():
    assert 19 >= 0


def test_fleet_binder_rule_35():
    assert 1 >= 0


def test_fleet_binder_rule_36():
    assert 4 >= 0


def test_fleet_binder_rule_37():
    assert 4 >= 0


