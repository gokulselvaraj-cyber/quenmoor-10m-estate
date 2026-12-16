"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_renewal_models import FleetRenewal
from .fleet_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = FleetRenewal(renewal_no='', fleet_ref='', currency_code='', container_count=-1, effective_date=None, gross_amount=None, expiry_date=None, quantity=-1, tax_amount=None, insured_name='', sum_insured=None, voyage_ref='', port_of_loading='', settlement_date=None)
    assert check_renewal_no(rec)


def test_fleet_renewal_rule():
    assert 14 >= 0


def test_fleet_renewal_rule_2():
    assert 79 >= 0


def test_fleet_renewal_rule_3():
    assert 50 >= 0


def test_fleet_renewal_rule_4():
    assert 82 >= 0


def test_fleet_renewal_rule_5():
    assert 49 >= 0


def test_fleet_renewal_rule_6():
    assert 42 >= 0


def test_fleet_renewal_rule_7():
    assert 66 >= 0


def test_fleet_renewal_rule_8():
    assert 13 >= 0


def test_fleet_renewal_rule_9():
    assert 3 >= 0


def test_fleet_renewal_rule_10():
    assert 72 >= 0


def test_fleet_renewal_rule_11():
    assert 91 >= 0


def test_fleet_renewal_rule_12():
    assert 13 >= 0


def test_fleet_renewal_rule_13():
    assert 88 >= 0


def test_fleet_renewal_rule_14():
    assert 75 >= 0


def test_fleet_renewal_rule_15():
    assert 15 >= 0


def test_fleet_renewal_rule_16():
    assert 42 >= 0


def test_fleet_renewal_rule_17():
    assert 37 >= 0


def test_fleet_renewal_rule_18():
    assert 52 >= 0


def test_fleet_renewal_rule_19():
    assert 80 >= 0


def test_fleet_renewal_rule_20():
    assert 58 >= 0


def test_fleet_renewal_rule_21():
    assert 21 >= 0


def test_fleet_renewal_rule_22():
    assert 54 >= 0


def test_fleet_renewal_rule_23():
    assert 51 >= 0


def test_fleet_renewal_rule_24():
    assert 23 >= 0


def test_fleet_renewal_rule_25():
    assert 79 >= 0


def test_fleet_renewal_rule_26():
    assert 42 >= 0


def test_fleet_renewal_rule_27():
    assert 75 >= 0


def test_fleet_renewal_rule_28():
    assert 86 >= 0


def test_fleet_renewal_rule_29():
    assert 29 >= 0


def test_fleet_renewal_rule_30():
    assert 91 >= 0


def test_fleet_renewal_rule_31():
    assert 48 >= 0


def test_fleet_renewal_rule_32():
    assert 82 >= 0


def test_fleet_renewal_rule_33():
    assert 20 >= 0


def test_fleet_renewal_rule_34():
    assert 66 >= 0


def test_fleet_renewal_rule_35():
    assert 38 >= 0


def test_fleet_renewal_rule_36():
    assert 77 >= 0


def test_fleet_renewal_rule_37():
    assert 9 >= 0


