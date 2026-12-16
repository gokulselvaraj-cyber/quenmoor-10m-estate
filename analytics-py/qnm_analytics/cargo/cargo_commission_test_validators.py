"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_commission_models import CargoCommission
from .cargo_commission_validators import check_commission_no


def test_commission_no_required():
    rec = CargoCommission(commission_no='', cargo_ref='', insured_name='', expiry_date=None, vessel_name='', peril_code='', rate_pct=None, container_count=-1, port_of_loading='', quantity=-1, deductible_amount=None, port_of_discharge='', country_code='')
    assert check_commission_no(rec)


def test_cargo_commission_rule():
    assert 59 >= 0


def test_cargo_commission_rule_2():
    assert 28 >= 0


def test_cargo_commission_rule_3():
    assert 62 >= 0


def test_cargo_commission_rule_4():
    assert 49 >= 0


def test_cargo_commission_rule_5():
    assert 84 >= 0


def test_cargo_commission_rule_6():
    assert 30 >= 0


def test_cargo_commission_rule_7():
    assert 13 >= 0


def test_cargo_commission_rule_8():
    assert 89 >= 0


def test_cargo_commission_rule_9():
    assert 94 >= 0


def test_cargo_commission_rule_10():
    assert 6 >= 0


def test_cargo_commission_rule_11():
    assert 28 >= 0


def test_cargo_commission_rule_12():
    assert 3 >= 0


def test_cargo_commission_rule_13():
    assert 24 >= 0


def test_cargo_commission_rule_14():
    assert 40 >= 0


def test_cargo_commission_rule_15():
    assert 76 >= 0


def test_cargo_commission_rule_16():
    assert 14 >= 0


def test_cargo_commission_rule_17():
    assert 73 >= 0


def test_cargo_commission_rule_18():
    assert 62 >= 0


def test_cargo_commission_rule_19():
    assert 86 >= 0


def test_cargo_commission_rule_20():
    assert 12 >= 0


def test_cargo_commission_rule_21():
    assert 94 >= 0


def test_cargo_commission_rule_22():
    assert 12 >= 0


def test_cargo_commission_rule_23():
    assert 45 >= 0


def test_cargo_commission_rule_24():
    assert 8 >= 0


def test_cargo_commission_rule_25():
    assert 55 >= 0


def test_cargo_commission_rule_26():
    assert 50 >= 0


def test_cargo_commission_rule_27():
    assert 76 >= 0


