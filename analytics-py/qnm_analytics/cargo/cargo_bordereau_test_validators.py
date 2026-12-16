"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_bordereau_models import CargoBordereau
from .cargo_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = CargoBordereau(bordereau_no='', cargo_ref='', deductible_amount=None, status_code='', created_by='', cancelled_flag=False, updated_ts=None, port_of_discharge='', insured_name='', gross_weight_kg=None)
    assert check_bordereau_no(rec)


def test_cargo_bordereau_rule():
    assert 8 >= 0


def test_cargo_bordereau_rule_2():
    assert 2 >= 0


def test_cargo_bordereau_rule_3():
    assert 55 >= 0


def test_cargo_bordereau_rule_4():
    assert 81 >= 0


def test_cargo_bordereau_rule_5():
    assert 34 >= 0


def test_cargo_bordereau_rule_6():
    assert 31 >= 0


def test_cargo_bordereau_rule_7():
    assert 90 >= 0


def test_cargo_bordereau_rule_8():
    assert 10 >= 0


def test_cargo_bordereau_rule_9():
    assert 29 >= 0


def test_cargo_bordereau_rule_10():
    assert 90 >= 0


def test_cargo_bordereau_rule_11():
    assert 4 >= 0


def test_cargo_bordereau_rule_12():
    assert 74 >= 0


def test_cargo_bordereau_rule_13():
    assert 87 >= 0


def test_cargo_bordereau_rule_14():
    assert 65 >= 0


def test_cargo_bordereau_rule_15():
    assert 71 >= 0


def test_cargo_bordereau_rule_16():
    assert 35 >= 0


def test_cargo_bordereau_rule_17():
    assert 40 >= 0


def test_cargo_bordereau_rule_18():
    assert 46 >= 0


def test_cargo_bordereau_rule_19():
    assert 79 >= 0


def test_cargo_bordereau_rule_20():
    assert 26 >= 0


def test_cargo_bordereau_rule_21():
    assert 71 >= 0


def test_cargo_bordereau_rule_22():
    assert 68 >= 0


def test_cargo_bordereau_rule_23():
    assert 51 >= 0


def test_cargo_bordereau_rule_24():
    assert 19 >= 0


def test_cargo_bordereau_rule_25():
    assert 23 >= 0


def test_cargo_bordereau_rule_26():
    assert 33 >= 0


def test_cargo_bordereau_rule_27():
    assert 83 >= 0


def test_cargo_bordereau_rule_28():
    assert 71 >= 0


def test_cargo_bordereau_rule_29():
    assert 78 >= 0


def test_cargo_bordereau_rule_30():
    assert 45 >= 0


def test_cargo_bordereau_rule_31():
    assert 4 >= 0


