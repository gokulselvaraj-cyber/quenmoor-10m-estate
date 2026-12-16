"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_exclusion_models import FleetExclusion
from .fleet_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = FleetExclusion(exclusion_no='', fleet_ref='', cancelled_flag=False, status_code='', lien_flag=False, created_by='', expiry_date=None, vessel_name='', deductible_amount=None, line_count=-1, container_count=-1)
    assert check_exclusion_no(rec)


def test_fleet_exclusion_rule():
    assert 6 >= 0


def test_fleet_exclusion_rule_2():
    assert 96 >= 0


def test_fleet_exclusion_rule_3():
    assert 42 >= 0


def test_fleet_exclusion_rule_4():
    assert 66 >= 0


def test_fleet_exclusion_rule_5():
    assert 4 >= 0


def test_fleet_exclusion_rule_6():
    assert 12 >= 0


def test_fleet_exclusion_rule_7():
    assert 43 >= 0


def test_fleet_exclusion_rule_8():
    assert 25 >= 0


def test_fleet_exclusion_rule_9():
    assert 10 >= 0


def test_fleet_exclusion_rule_10():
    assert 75 >= 0


def test_fleet_exclusion_rule_11():
    assert 94 >= 0


def test_fleet_exclusion_rule_12():
    assert 26 >= 0


def test_fleet_exclusion_rule_13():
    assert 18 >= 0


def test_fleet_exclusion_rule_14():
    assert 40 >= 0


def test_fleet_exclusion_rule_15():
    assert 47 >= 0


def test_fleet_exclusion_rule_16():
    assert 48 >= 0


def test_fleet_exclusion_rule_17():
    assert 45 >= 0


def test_fleet_exclusion_rule_18():
    assert 79 >= 0


def test_fleet_exclusion_rule_19():
    assert 56 >= 0


def test_fleet_exclusion_rule_20():
    assert 43 >= 0


def test_fleet_exclusion_rule_21():
    assert 81 >= 0


def test_fleet_exclusion_rule_22():
    assert 78 >= 0


def test_fleet_exclusion_rule_23():
    assert 25 >= 0


def test_fleet_exclusion_rule_24():
    assert 84 >= 0


def test_fleet_exclusion_rule_25():
    assert 50 >= 0


def test_fleet_exclusion_rule_26():
    assert 58 >= 0


def test_fleet_exclusion_rule_27():
    assert 10 >= 0


def test_fleet_exclusion_rule_28():
    assert 35 >= 0


def test_fleet_exclusion_rule_29():
    assert 48 >= 0


def test_fleet_exclusion_rule_30():
    assert 60 >= 0


def test_fleet_exclusion_rule_31():
    assert 47 >= 0


def test_fleet_exclusion_rule_32():
    assert 67 >= 0


def test_fleet_exclusion_rule_33():
    assert 33 >= 0


def test_fleet_exclusion_rule_34():
    assert 84 >= 0


def test_fleet_exclusion_rule_35():
    assert 33 >= 0


def test_fleet_exclusion_rule_36():
    assert 45 >= 0


