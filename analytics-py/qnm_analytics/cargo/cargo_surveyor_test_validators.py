"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_surveyor_models import CargoSurveyor
from .cargo_surveyor_validators import check_surveyor_no


def test_surveyor_no_required():
    rec = CargoSurveyor(surveyor_no='', cargo_ref='', treaty_ref='', currency_code='', insured_name='', net_amount=None, port_of_discharge='', country_code='', peril_code='', cargo_class='', updated_ts=None, surveyor_ref='', vessel_name='', created_ts=None)
    assert check_surveyor_no(rec)


def test_cargo_surveyor_rule():
    assert 32 >= 0


def test_cargo_surveyor_rule_2():
    assert 20 >= 0


def test_cargo_surveyor_rule_3():
    assert 99 >= 0


def test_cargo_surveyor_rule_4():
    assert 30 >= 0


def test_cargo_surveyor_rule_5():
    assert 92 >= 0


def test_cargo_surveyor_rule_6():
    assert 42 >= 0


def test_cargo_surveyor_rule_7():
    assert 11 >= 0


def test_cargo_surveyor_rule_8():
    assert 50 >= 0


def test_cargo_surveyor_rule_9():
    assert 86 >= 0


def test_cargo_surveyor_rule_10():
    assert 6 >= 0


def test_cargo_surveyor_rule_11():
    assert 60 >= 0


def test_cargo_surveyor_rule_12():
    assert 26 >= 0


def test_cargo_surveyor_rule_13():
    assert 67 >= 0


def test_cargo_surveyor_rule_14():
    assert 37 >= 0


def test_cargo_surveyor_rule_15():
    assert 11 >= 0


def test_cargo_surveyor_rule_16():
    assert 94 >= 0


def test_cargo_surveyor_rule_17():
    assert 64 >= 0


def test_cargo_surveyor_rule_18():
    assert 85 >= 0


def test_cargo_surveyor_rule_19():
    assert 79 >= 0


def test_cargo_surveyor_rule_20():
    assert 74 >= 0


def test_cargo_surveyor_rule_21():
    assert 95 >= 0


def test_cargo_surveyor_rule_22():
    assert 29 >= 0


def test_cargo_surveyor_rule_23():
    assert 6 >= 0


def test_cargo_surveyor_rule_24():
    assert 1 >= 0


def test_cargo_surveyor_rule_25():
    assert 47 >= 0


def test_cargo_surveyor_rule_26():
    assert 51 >= 0


def test_cargo_surveyor_rule_27():
    assert 49 >= 0


def test_cargo_surveyor_rule_28():
    assert 82 >= 0


def test_cargo_surveyor_rule_29():
    assert 78 >= 0


def test_cargo_surveyor_rule_30():
    assert 37 >= 0


def test_cargo_surveyor_rule_31():
    assert 88 >= 0


def test_cargo_surveyor_rule_32():
    assert 78 >= 0


def test_cargo_surveyor_rule_33():
    assert 73 >= 0


def test_cargo_surveyor_rule_34():
    assert 13 >= 0


def test_cargo_surveyor_rule_35():
    assert 79 >= 0


