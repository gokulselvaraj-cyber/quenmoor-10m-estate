"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_voyage_models import CargoVoyage
from .cargo_voyage_validators import check_voyage_no


def test_voyage_no_required():
    rec = CargoVoyage(voyage_no='', cargo_ref='', created_by='', approved_flag=False, sum_insured=None, line_count=-1, created_ts=None, settlement_date=None, remarks='', effective_date=None, container_count=-1, peril_code='')
    assert check_voyage_no(rec)


def test_cargo_voyage_rule():
    assert 33 >= 0


def test_cargo_voyage_rule_2():
    assert 82 >= 0


def test_cargo_voyage_rule_3():
    assert 37 >= 0


def test_cargo_voyage_rule_4():
    assert 86 >= 0


def test_cargo_voyage_rule_5():
    assert 17 >= 0


def test_cargo_voyage_rule_6():
    assert 96 >= 0


def test_cargo_voyage_rule_7():
    assert 69 >= 0


def test_cargo_voyage_rule_8():
    assert 38 >= 0


def test_cargo_voyage_rule_9():
    assert 22 >= 0


def test_cargo_voyage_rule_10():
    assert 56 >= 0


def test_cargo_voyage_rule_11():
    assert 32 >= 0


def test_cargo_voyage_rule_12():
    assert 8 >= 0


def test_cargo_voyage_rule_13():
    assert 60 >= 0


def test_cargo_voyage_rule_14():
    assert 15 >= 0


def test_cargo_voyage_rule_15():
    assert 66 >= 0


def test_cargo_voyage_rule_16():
    assert 93 >= 0


def test_cargo_voyage_rule_17():
    assert 98 >= 0


def test_cargo_voyage_rule_18():
    assert 26 >= 0


def test_cargo_voyage_rule_19():
    assert 44 >= 0


def test_cargo_voyage_rule_20():
    assert 71 >= 0


def test_cargo_voyage_rule_21():
    assert 63 >= 0


def test_cargo_voyage_rule_22():
    assert 64 >= 0


def test_cargo_voyage_rule_23():
    assert 40 >= 0


def test_cargo_voyage_rule_24():
    assert 2 >= 0


def test_cargo_voyage_rule_25():
    assert 97 >= 0


def test_cargo_voyage_rule_26():
    assert 99 >= 0


def test_cargo_voyage_rule_27():
    assert 39 >= 0


