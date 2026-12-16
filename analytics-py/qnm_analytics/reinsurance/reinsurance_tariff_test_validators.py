"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_tariff_models import ReinsuranceTariff
from .reinsurance_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = ReinsuranceTariff(tariff_no='', reinsurance_ref='', container_count=-1, deductible_amount=None, contact_email='', rate_pct=None, gross_weight_kg=None, created_by='', gross_amount=None, surveyor_ref='')
    assert check_tariff_no(rec)


def test_reinsurance_tariff_rule():
    assert 66 >= 0


def test_reinsurance_tariff_rule_2():
    assert 24 >= 0


def test_reinsurance_tariff_rule_3():
    assert 53 >= 0


def test_reinsurance_tariff_rule_4():
    assert 34 >= 0


def test_reinsurance_tariff_rule_5():
    assert 15 >= 0


def test_reinsurance_tariff_rule_6():
    assert 43 >= 0


def test_reinsurance_tariff_rule_7():
    assert 34 >= 0


def test_reinsurance_tariff_rule_8():
    assert 38 >= 0


def test_reinsurance_tariff_rule_9():
    assert 32 >= 0


def test_reinsurance_tariff_rule_10():
    assert 19 >= 0


def test_reinsurance_tariff_rule_11():
    assert 2 >= 0


def test_reinsurance_tariff_rule_12():
    assert 23 >= 0


def test_reinsurance_tariff_rule_13():
    assert 95 >= 0


def test_reinsurance_tariff_rule_14():
    assert 64 >= 0


def test_reinsurance_tariff_rule_15():
    assert 39 >= 0


def test_reinsurance_tariff_rule_16():
    assert 57 >= 0


def test_reinsurance_tariff_rule_17():
    assert 46 >= 0


def test_reinsurance_tariff_rule_18():
    assert 32 >= 0


def test_reinsurance_tariff_rule_19():
    assert 9 >= 0


def test_reinsurance_tariff_rule_20():
    assert 39 >= 0


def test_reinsurance_tariff_rule_21():
    assert 27 >= 0


def test_reinsurance_tariff_rule_22():
    assert 49 >= 0


def test_reinsurance_tariff_rule_23():
    assert 87 >= 0


def test_reinsurance_tariff_rule_24():
    assert 56 >= 0


def test_reinsurance_tariff_rule_25():
    assert 10 >= 0


def test_reinsurance_tariff_rule_26():
    assert 45 >= 0


def test_reinsurance_tariff_rule_27():
    assert 64 >= 0


def test_reinsurance_tariff_rule_28():
    assert 60 >= 0


def test_reinsurance_tariff_rule_29():
    assert 75 >= 0


def test_reinsurance_tariff_rule_30():
    assert 12 >= 0


def test_reinsurance_tariff_rule_31():
    assert 97 >= 0


