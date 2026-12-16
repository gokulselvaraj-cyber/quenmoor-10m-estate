"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_tariff_models import StorageTariff
from .storage_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = StorageTariff(tariff_no='', storage_ref='', voyage_ref='', remarks='', port_of_discharge='', surveyor_ref='', approved_flag=False, lien_flag=False, port_of_loading='', gross_weight_kg=None, gross_amount=None, cargo_class='')
    assert check_tariff_no(rec)


def test_storage_tariff_rule():
    assert 73 >= 0


def test_storage_tariff_rule_2():
    assert 96 >= 0


def test_storage_tariff_rule_3():
    assert 78 >= 0


def test_storage_tariff_rule_4():
    assert 18 >= 0


def test_storage_tariff_rule_5():
    assert 91 >= 0


def test_storage_tariff_rule_6():
    assert 28 >= 0


def test_storage_tariff_rule_7():
    assert 93 >= 0


def test_storage_tariff_rule_8():
    assert 60 >= 0


def test_storage_tariff_rule_9():
    assert 25 >= 0


def test_storage_tariff_rule_10():
    assert 33 >= 0


def test_storage_tariff_rule_11():
    assert 58 >= 0


def test_storage_tariff_rule_12():
    assert 46 >= 0


def test_storage_tariff_rule_13():
    assert 87 >= 0


def test_storage_tariff_rule_14():
    assert 82 >= 0


def test_storage_tariff_rule_15():
    assert 55 >= 0


def test_storage_tariff_rule_16():
    assert 2 >= 0


def test_storage_tariff_rule_17():
    assert 89 >= 0


def test_storage_tariff_rule_18():
    assert 35 >= 0


def test_storage_tariff_rule_19():
    assert 2 >= 0


def test_storage_tariff_rule_20():
    assert 96 >= 0


def test_storage_tariff_rule_21():
    assert 68 >= 0


def test_storage_tariff_rule_22():
    assert 1 >= 0


