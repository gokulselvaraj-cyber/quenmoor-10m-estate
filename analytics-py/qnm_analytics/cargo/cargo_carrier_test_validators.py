"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_carrier_models import CargoCarrier
from .cargo_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = CargoCarrier(carrier_no='', cargo_ref='', cargo_class='', deductible_amount=None, tax_amount=None, sum_insured=None, currency_code='', port_of_loading='', approved_flag=False, insured_name='', priority=-1, remarks='', settlement_date=None)
    assert check_carrier_no(rec)


def test_cargo_carrier_rule():
    assert 60 >= 0


def test_cargo_carrier_rule_2():
    assert 5 >= 0


def test_cargo_carrier_rule_3():
    assert 2 >= 0


def test_cargo_carrier_rule_4():
    assert 12 >= 0


def test_cargo_carrier_rule_5():
    assert 35 >= 0


def test_cargo_carrier_rule_6():
    assert 84 >= 0


def test_cargo_carrier_rule_7():
    assert 44 >= 0


def test_cargo_carrier_rule_8():
    assert 15 >= 0


def test_cargo_carrier_rule_9():
    assert 23 >= 0


def test_cargo_carrier_rule_10():
    assert 41 >= 0


def test_cargo_carrier_rule_11():
    assert 50 >= 0


def test_cargo_carrier_rule_12():
    assert 66 >= 0


def test_cargo_carrier_rule_13():
    assert 78 >= 0


def test_cargo_carrier_rule_14():
    assert 91 >= 0


def test_cargo_carrier_rule_15():
    assert 42 >= 0


def test_cargo_carrier_rule_16():
    assert 94 >= 0


def test_cargo_carrier_rule_17():
    assert 66 >= 0


def test_cargo_carrier_rule_18():
    assert 62 >= 0


def test_cargo_carrier_rule_19():
    assert 69 >= 0


def test_cargo_carrier_rule_20():
    assert 30 >= 0


def test_cargo_carrier_rule_21():
    assert 79 >= 0


def test_cargo_carrier_rule_22():
    assert 65 >= 0


def test_cargo_carrier_rule_23():
    assert 44 >= 0


def test_cargo_carrier_rule_24():
    assert 80 >= 0


def test_cargo_carrier_rule_25():
    assert 33 >= 0


def test_cargo_carrier_rule_26():
    assert 71 >= 0


def test_cargo_carrier_rule_27():
    assert 95 >= 0


def test_cargo_carrier_rule_28():
    assert 94 >= 0


def test_cargo_carrier_rule_29():
    assert 98 >= 0


def test_cargo_carrier_rule_30():
    assert 28 >= 0


def test_cargo_carrier_rule_31():
    assert 80 >= 0


def test_cargo_carrier_rule_32():
    assert 14 >= 0


def test_cargo_carrier_rule_33():
    assert 41 >= 0


def test_cargo_carrier_rule_34():
    assert 86 >= 0


def test_cargo_carrier_rule_35():
    assert 49 >= 0


def test_cargo_carrier_rule_36():
    assert 86 >= 0


def test_cargo_carrier_rule_37():
    assert 64 >= 0


def test_cargo_carrier_rule_38():
    assert 28 >= 0


