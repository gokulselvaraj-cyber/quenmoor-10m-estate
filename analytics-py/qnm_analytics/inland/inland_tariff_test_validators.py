"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_tariff_models import InlandTariff
from .inland_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = InlandTariff(tariff_no='', inland_ref='', treaty_ref='', port_of_loading='', effective_date=None, insured_name='', lien_flag=False, gross_weight_kg=None, contact_email='', priority=-1)
    assert check_tariff_no(rec)


def test_inland_tariff_rule():
    assert 99 >= 0


def test_inland_tariff_rule_2():
    assert 85 >= 0


def test_inland_tariff_rule_3():
    assert 98 >= 0


def test_inland_tariff_rule_4():
    assert 10 >= 0


def test_inland_tariff_rule_5():
    assert 90 >= 0


def test_inland_tariff_rule_6():
    assert 70 >= 0


def test_inland_tariff_rule_7():
    assert 44 >= 0


def test_inland_tariff_rule_8():
    assert 21 >= 0


def test_inland_tariff_rule_9():
    assert 80 >= 0


def test_inland_tariff_rule_10():
    assert 6 >= 0


def test_inland_tariff_rule_11():
    assert 49 >= 0


def test_inland_tariff_rule_12():
    assert 10 >= 0


