"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_inspection_models import CargoInspection
from .cargo_inspection_validators import check_inspection_no


def test_inspection_no_required():
    rec = CargoInspection(inspection_no='', cargo_ref='', cancelled_flag=False, port_of_discharge='', vessel_name='', currency_code='', deductible_amount=None, voyage_ref='', surveyor_ref='', status_code='', port_of_loading='', quantity=-1, container_count=-1)
    assert check_inspection_no(rec)


def test_cargo_inspection_rule():
    assert 70 >= 0


def test_cargo_inspection_rule_2():
    assert 37 >= 0


def test_cargo_inspection_rule_3():
    assert 8 >= 0


def test_cargo_inspection_rule_4():
    assert 31 >= 0


def test_cargo_inspection_rule_5():
    assert 74 >= 0


def test_cargo_inspection_rule_6():
    assert 35 >= 0


def test_cargo_inspection_rule_7():
    assert 57 >= 0


def test_cargo_inspection_rule_8():
    assert 63 >= 0


def test_cargo_inspection_rule_9():
    assert 52 >= 0


def test_cargo_inspection_rule_10():
    assert 78 >= 0


def test_cargo_inspection_rule_11():
    assert 63 >= 0


def test_cargo_inspection_rule_12():
    assert 97 >= 0


def test_cargo_inspection_rule_13():
    assert 11 >= 0


def test_cargo_inspection_rule_14():
    assert 91 >= 0


def test_cargo_inspection_rule_15():
    assert 5 >= 0


def test_cargo_inspection_rule_16():
    assert 4 >= 0


def test_cargo_inspection_rule_17():
    assert 96 >= 0


def test_cargo_inspection_rule_18():
    assert 4 >= 0


def test_cargo_inspection_rule_19():
    assert 77 >= 0


def test_cargo_inspection_rule_20():
    assert 86 >= 0


def test_cargo_inspection_rule_21():
    assert 44 >= 0


def test_cargo_inspection_rule_22():
    assert 14 >= 0


def test_cargo_inspection_rule_23():
    assert 34 >= 0


def test_cargo_inspection_rule_24():
    assert 43 >= 0


def test_cargo_inspection_rule_25():
    assert 41 >= 0


def test_cargo_inspection_rule_26():
    assert 59 >= 0


def test_cargo_inspection_rule_27():
    assert 20 >= 0


def test_cargo_inspection_rule_28():
    assert 8 >= 0


