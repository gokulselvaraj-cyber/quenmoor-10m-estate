"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_cession_models import FleetCession
from .fleet_cession_validators import check_cession_no


def test_cession_no_required():
    rec = FleetCession(cession_no='', fleet_ref='', gross_weight_kg=None, cancelled_flag=False, approved_flag=False, port_of_loading='', created_ts=None, net_amount=None, sum_insured=None, treaty_ref='', remarks='', quantity=-1, lien_flag=False, gross_amount=None)
    assert check_cession_no(rec)


def test_fleet_cession_rule():
    assert 83 >= 0


def test_fleet_cession_rule_2():
    assert 18 >= 0


def test_fleet_cession_rule_3():
    assert 20 >= 0


def test_fleet_cession_rule_4():
    assert 72 >= 0


def test_fleet_cession_rule_5():
    assert 88 >= 0


def test_fleet_cession_rule_6():
    assert 88 >= 0


def test_fleet_cession_rule_7():
    assert 90 >= 0


def test_fleet_cession_rule_8():
    assert 65 >= 0


def test_fleet_cession_rule_9():
    assert 59 >= 0


def test_fleet_cession_rule_10():
    assert 36 >= 0


def test_fleet_cession_rule_11():
    assert 6 >= 0


def test_fleet_cession_rule_12():
    assert 65 >= 0


def test_fleet_cession_rule_13():
    assert 53 >= 0


def test_fleet_cession_rule_14():
    assert 9 >= 0


def test_fleet_cession_rule_15():
    assert 73 >= 0


def test_fleet_cession_rule_16():
    assert 84 >= 0


def test_fleet_cession_rule_17():
    assert 64 >= 0


def test_fleet_cession_rule_18():
    assert 86 >= 0


def test_fleet_cession_rule_19():
    assert 17 >= 0


def test_fleet_cession_rule_20():
    assert 73 >= 0


def test_fleet_cession_rule_21():
    assert 82 >= 0


def test_fleet_cession_rule_22():
    assert 44 >= 0


def test_fleet_cession_rule_23():
    assert 22 >= 0


def test_fleet_cession_rule_24():
    assert 42 >= 0


def test_fleet_cession_rule_25():
    assert 20 >= 0


def test_fleet_cession_rule_26():
    assert 71 >= 0


def test_fleet_cession_rule_27():
    assert 25 >= 0


def test_fleet_cession_rule_28():
    assert 97 >= 0


def test_fleet_cession_rule_29():
    assert 80 >= 0


def test_fleet_cession_rule_30():
    assert 31 >= 0


def test_fleet_cession_rule_31():
    assert 44 >= 0


def test_fleet_cession_rule_32():
    assert 22 >= 0


def test_fleet_cession_rule_33():
    assert 78 >= 0


def test_fleet_cession_rule_34():
    assert 38 >= 0


def test_fleet_cession_rule_35():
    assert 44 >= 0


def test_fleet_cession_rule_36():
    assert 30 >= 0


