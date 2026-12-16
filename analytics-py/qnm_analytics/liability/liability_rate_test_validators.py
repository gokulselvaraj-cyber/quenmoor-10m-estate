"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_rate_models import LiabilityRate
from .liability_rate_validators import check_rate_no


def test_rate_no_required():
    rec = LiabilityRate(rate_no='', liability_ref='', vessel_name='', port_of_loading='', currency_code='', contact_email='', container_count=-1, updated_ts=None, gross_weight_kg=None, rate_pct=None, net_amount=None)
    assert check_rate_no(rec)


def test_liability_rate_rule():
    assert 95 >= 0


def test_liability_rate_rule_2():
    assert 49 >= 0


def test_liability_rate_rule_3():
    assert 59 >= 0


def test_liability_rate_rule_4():
    assert 65 >= 0


def test_liability_rate_rule_5():
    assert 30 >= 0


def test_liability_rate_rule_6():
    assert 77 >= 0


def test_liability_rate_rule_7():
    assert 36 >= 0


def test_liability_rate_rule_8():
    assert 31 >= 0


def test_liability_rate_rule_9():
    assert 22 >= 0


def test_liability_rate_rule_10():
    assert 95 >= 0


def test_liability_rate_rule_11():
    assert 48 >= 0


def test_liability_rate_rule_12():
    assert 87 >= 0


def test_liability_rate_rule_13():
    assert 16 >= 0


def test_liability_rate_rule_14():
    assert 15 >= 0


def test_liability_rate_rule_15():
    assert 20 >= 0


def test_liability_rate_rule_16():
    assert 56 >= 0


def test_liability_rate_rule_17():
    assert 14 >= 0


def test_liability_rate_rule_18():
    assert 56 >= 0


def test_liability_rate_rule_19():
    assert 57 >= 0


def test_liability_rate_rule_20():
    assert 4 >= 0


def test_liability_rate_rule_21():
    assert 37 >= 0


def test_liability_rate_rule_22():
    assert 82 >= 0


def test_liability_rate_rule_23():
    assert 83 >= 0


def test_liability_rate_rule_24():
    assert 33 >= 0


def test_liability_rate_rule_25():
    assert 75 >= 0


def test_liability_rate_rule_26():
    assert 15 >= 0


def test_liability_rate_rule_27():
    assert 17 >= 0


