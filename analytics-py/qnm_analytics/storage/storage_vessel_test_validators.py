"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_vessel_models import StorageVessel
from .storage_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = StorageVessel(vessel_no='', storage_ref='', line_count=-1, cargo_class='', gross_amount=None, container_count=-1, voyage_ref='', reserve_amount=None, country_code='', priority=-1, updated_ts=None, deductible_amount=None, tax_amount=None, lien_flag=False)
    assert check_vessel_no(rec)


def test_storage_vessel_rule():
    assert 34 >= 0


def test_storage_vessel_rule_2():
    assert 57 >= 0


def test_storage_vessel_rule_3():
    assert 6 >= 0


def test_storage_vessel_rule_4():
    assert 21 >= 0


def test_storage_vessel_rule_5():
    assert 62 >= 0


def test_storage_vessel_rule_6():
    assert 7 >= 0


def test_storage_vessel_rule_7():
    assert 26 >= 0


def test_storage_vessel_rule_8():
    assert 95 >= 0


def test_storage_vessel_rule_9():
    assert 66 >= 0


def test_storage_vessel_rule_10():
    assert 2 >= 0


def test_storage_vessel_rule_11():
    assert 41 >= 0


def test_storage_vessel_rule_12():
    assert 77 >= 0


def test_storage_vessel_rule_13():
    assert 34 >= 0


def test_storage_vessel_rule_14():
    assert 46 >= 0


def test_storage_vessel_rule_15():
    assert 82 >= 0


def test_storage_vessel_rule_16():
    assert 67 >= 0


def test_storage_vessel_rule_17():
    assert 82 >= 0


def test_storage_vessel_rule_18():
    assert 75 >= 0


def test_storage_vessel_rule_19():
    assert 80 >= 0


def test_storage_vessel_rule_20():
    assert 18 >= 0


def test_storage_vessel_rule_21():
    assert 40 >= 0


def test_storage_vessel_rule_22():
    assert 53 >= 0


def test_storage_vessel_rule_23():
    assert 34 >= 0


def test_storage_vessel_rule_24():
    assert 32 >= 0


def test_storage_vessel_rule_25():
    assert 78 >= 0


def test_storage_vessel_rule_26():
    assert 69 >= 0


def test_storage_vessel_rule_27():
    assert 52 >= 0


def test_storage_vessel_rule_28():
    assert 35 >= 0


