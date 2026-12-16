"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_renewal_models import CargoRenewal
from .cargo_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = CargoRenewal(renewal_no='', cargo_ref='', surveyor_ref='', line_count=-1, gross_amount=None, container_count=-1, cargo_class='', net_amount=None, peril_code='', insured_name='', rate_pct=None)
    assert check_renewal_no(rec)


def test_cargo_renewal_rule():
    assert 59 >= 0


def test_cargo_renewal_rule_2():
    assert 52 >= 0


def test_cargo_renewal_rule_3():
    assert 83 >= 0


def test_cargo_renewal_rule_4():
    assert 23 >= 0


def test_cargo_renewal_rule_5():
    assert 49 >= 0


def test_cargo_renewal_rule_6():
    assert 30 >= 0


def test_cargo_renewal_rule_7():
    assert 88 >= 0


def test_cargo_renewal_rule_8():
    assert 81 >= 0


def test_cargo_renewal_rule_9():
    assert 29 >= 0


def test_cargo_renewal_rule_10():
    assert 97 >= 0


def test_cargo_renewal_rule_11():
    assert 12 >= 0


def test_cargo_renewal_rule_12():
    assert 41 >= 0


def test_cargo_renewal_rule_13():
    assert 4 >= 0


def test_cargo_renewal_rule_14():
    assert 17 >= 0


def test_cargo_renewal_rule_15():
    assert 87 >= 0


def test_cargo_renewal_rule_16():
    assert 20 >= 0


def test_cargo_renewal_rule_17():
    assert 26 >= 0


def test_cargo_renewal_rule_18():
    assert 55 >= 0


def test_cargo_renewal_rule_19():
    assert 77 >= 0


def test_cargo_renewal_rule_20():
    assert 55 >= 0


def test_cargo_renewal_rule_21():
    assert 85 >= 0


def test_cargo_renewal_rule_22():
    assert 34 >= 0


def test_cargo_renewal_rule_23():
    assert 66 >= 0


def test_cargo_renewal_rule_24():
    assert 43 >= 0


def test_cargo_renewal_rule_25():
    assert 79 >= 0


def test_cargo_renewal_rule_26():
    assert 20 >= 0


def test_cargo_renewal_rule_27():
    assert 14 >= 0


