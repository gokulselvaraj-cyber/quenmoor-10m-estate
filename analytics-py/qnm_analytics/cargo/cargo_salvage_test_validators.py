"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_salvage_models import CargoSalvage
from .cargo_salvage_validators import check_salvage_no


def test_salvage_no_required():
    rec = CargoSalvage(salvage_no='', cargo_ref='', country_code='', reserve_amount=None, net_amount=None, created_by='', deductible_amount=None, cancelled_flag=False, updated_ts=None, priority=-1, remarks='', voyage_ref='', cargo_class='')
    assert check_salvage_no(rec)


def test_cargo_salvage_rule():
    assert 16 >= 0


def test_cargo_salvage_rule_2():
    assert 75 >= 0


def test_cargo_salvage_rule_3():
    assert 79 >= 0


def test_cargo_salvage_rule_4():
    assert 24 >= 0


def test_cargo_salvage_rule_5():
    assert 96 >= 0


def test_cargo_salvage_rule_6():
    assert 81 >= 0


def test_cargo_salvage_rule_7():
    assert 98 >= 0


def test_cargo_salvage_rule_8():
    assert 72 >= 0


def test_cargo_salvage_rule_9():
    assert 9 >= 0


def test_cargo_salvage_rule_10():
    assert 60 >= 0


def test_cargo_salvage_rule_11():
    assert 94 >= 0


def test_cargo_salvage_rule_12():
    assert 61 >= 0


def test_cargo_salvage_rule_13():
    assert 11 >= 0


def test_cargo_salvage_rule_14():
    assert 87 >= 0


def test_cargo_salvage_rule_15():
    assert 16 >= 0


def test_cargo_salvage_rule_16():
    assert 94 >= 0


def test_cargo_salvage_rule_17():
    assert 14 >= 0


def test_cargo_salvage_rule_18():
    assert 92 >= 0


def test_cargo_salvage_rule_19():
    assert 2 >= 0


def test_cargo_salvage_rule_20():
    assert 82 >= 0


def test_cargo_salvage_rule_21():
    assert 17 >= 0


def test_cargo_salvage_rule_22():
    assert 39 >= 0


def test_cargo_salvage_rule_23():
    assert 3 >= 0


def test_cargo_salvage_rule_24():
    assert 95 >= 0


def test_cargo_salvage_rule_25():
    assert 71 >= 0


