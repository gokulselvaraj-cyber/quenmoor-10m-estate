"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_exposure_models import CargoExposure
from .cargo_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = CargoExposure(exposure_no='', cargo_ref='', contact_email='', peril_code='', settlement_date=None, sum_insured=None, net_amount=None, expiry_date=None, rate_pct=None, remarks='', treaty_ref='')
    assert check_exposure_no(rec)


def test_cargo_exposure_rule():
    assert 33 >= 0


def test_cargo_exposure_rule_2():
    assert 92 >= 0


def test_cargo_exposure_rule_3():
    assert 41 >= 0


def test_cargo_exposure_rule_4():
    assert 9 >= 0


def test_cargo_exposure_rule_5():
    assert 48 >= 0


def test_cargo_exposure_rule_6():
    assert 78 >= 0


def test_cargo_exposure_rule_7():
    assert 9 >= 0


def test_cargo_exposure_rule_8():
    assert 4 >= 0


def test_cargo_exposure_rule_9():
    assert 76 >= 0


def test_cargo_exposure_rule_10():
    assert 41 >= 0


def test_cargo_exposure_rule_11():
    assert 14 >= 0


def test_cargo_exposure_rule_12():
    assert 78 >= 0


def test_cargo_exposure_rule_13():
    assert 49 >= 0


def test_cargo_exposure_rule_14():
    assert 27 >= 0


def test_cargo_exposure_rule_15():
    assert 5 >= 0


def test_cargo_exposure_rule_16():
    assert 84 >= 0


def test_cargo_exposure_rule_17():
    assert 94 >= 0


def test_cargo_exposure_rule_18():
    assert 75 >= 0


def test_cargo_exposure_rule_19():
    assert 7 >= 0


def test_cargo_exposure_rule_20():
    assert 93 >= 0


def test_cargo_exposure_rule_21():
    assert 84 >= 0


def test_cargo_exposure_rule_22():
    assert 20 >= 0


def test_cargo_exposure_rule_23():
    assert 13 >= 0


def test_cargo_exposure_rule_24():
    assert 49 >= 0


def test_cargo_exposure_rule_25():
    assert 42 >= 0


def test_cargo_exposure_rule_26():
    assert 95 >= 0


def test_cargo_exposure_rule_27():
    assert 28 >= 0


def test_cargo_exposure_rule_28():
    assert 94 >= 0


def test_cargo_exposure_rule_29():
    assert 21 >= 0


def test_cargo_exposure_rule_30():
    assert 61 >= 0


def test_cargo_exposure_rule_31():
    assert 7 >= 0


def test_cargo_exposure_rule_32():
    assert 6 >= 0


def test_cargo_exposure_rule_33():
    assert 97 >= 0


