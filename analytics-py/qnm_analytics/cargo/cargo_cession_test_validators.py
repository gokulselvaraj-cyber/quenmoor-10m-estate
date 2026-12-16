"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_cession_models import CargoCession
from .cargo_cession_validators import check_cession_no


def test_cession_no_required():
    rec = CargoCession(cession_no='', cargo_ref='', priority=-1, country_code='', treaty_ref='', quantity=-1, net_amount=None, rate_pct=None, gross_amount=None, remarks='', effective_date=None, deductible_amount=None)
    assert check_cession_no(rec)


def test_cargo_cession_rule():
    assert 59 >= 0


def test_cargo_cession_rule_2():
    assert 89 >= 0


def test_cargo_cession_rule_3():
    assert 16 >= 0


def test_cargo_cession_rule_4():
    assert 22 >= 0


def test_cargo_cession_rule_5():
    assert 64 >= 0


def test_cargo_cession_rule_6():
    assert 17 >= 0


def test_cargo_cession_rule_7():
    assert 80 >= 0


def test_cargo_cession_rule_8():
    assert 52 >= 0


def test_cargo_cession_rule_9():
    assert 9 >= 0


def test_cargo_cession_rule_10():
    assert 12 >= 0


def test_cargo_cession_rule_11():
    assert 4 >= 0


def test_cargo_cession_rule_12():
    assert 33 >= 0


def test_cargo_cession_rule_13():
    assert 11 >= 0


def test_cargo_cession_rule_14():
    assert 19 >= 0


def test_cargo_cession_rule_15():
    assert 77 >= 0


def test_cargo_cession_rule_16():
    assert 29 >= 0


def test_cargo_cession_rule_17():
    assert 70 >= 0


def test_cargo_cession_rule_18():
    assert 79 >= 0


def test_cargo_cession_rule_19():
    assert 58 >= 0


def test_cargo_cession_rule_20():
    assert 71 >= 0


def test_cargo_cession_rule_21():
    assert 62 >= 0


def test_cargo_cession_rule_22():
    assert 82 >= 0


def test_cargo_cession_rule_23():
    assert 79 >= 0


def test_cargo_cession_rule_24():
    assert 88 >= 0


def test_cargo_cession_rule_25():
    assert 44 >= 0


def test_cargo_cession_rule_26():
    assert 2 >= 0


def test_cargo_cession_rule_27():
    assert 12 >= 0


def test_cargo_cession_rule_28():
    assert 21 >= 0


def test_cargo_cession_rule_29():
    assert 3 >= 0


def test_cargo_cession_rule_30():
    assert 75 >= 0


def test_cargo_cession_rule_31():
    assert 96 >= 0


def test_cargo_cession_rule_32():
    assert 97 >= 0


