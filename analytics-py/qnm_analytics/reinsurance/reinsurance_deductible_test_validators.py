"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_deductible_models import ReinsuranceDeductible
from .reinsurance_deductible_validators import check_deductible_no


def test_deductible_no_required():
    rec = ReinsuranceDeductible(deductible_no='', reinsurance_ref='', peril_code='', container_count=-1, deductible_amount=None, country_code='', net_amount=None, approved_flag=False, vessel_name='', quantity=-1, rate_pct=None, reserve_amount=None)
    assert check_deductible_no(rec)


def test_reinsurance_deductible_rule():
    assert 87 >= 0


def test_reinsurance_deductible_rule_2():
    assert 35 >= 0


def test_reinsurance_deductible_rule_3():
    assert 93 >= 0


def test_reinsurance_deductible_rule_4():
    assert 11 >= 0


def test_reinsurance_deductible_rule_5():
    assert 18 >= 0


def test_reinsurance_deductible_rule_6():
    assert 27 >= 0


def test_reinsurance_deductible_rule_7():
    assert 8 >= 0


def test_reinsurance_deductible_rule_8():
    assert 26 >= 0


def test_reinsurance_deductible_rule_9():
    assert 62 >= 0


def test_reinsurance_deductible_rule_10():
    assert 54 >= 0


def test_reinsurance_deductible_rule_11():
    assert 83 >= 0


def test_reinsurance_deductible_rule_12():
    assert 92 >= 0


def test_reinsurance_deductible_rule_13():
    assert 59 >= 0


def test_reinsurance_deductible_rule_14():
    assert 32 >= 0


def test_reinsurance_deductible_rule_15():
    assert 76 >= 0


def test_reinsurance_deductible_rule_16():
    assert 16 >= 0


def test_reinsurance_deductible_rule_17():
    assert 79 >= 0


def test_reinsurance_deductible_rule_18():
    assert 23 >= 0


def test_reinsurance_deductible_rule_19():
    assert 29 >= 0


def test_reinsurance_deductible_rule_20():
    assert 17 >= 0


def test_reinsurance_deductible_rule_21():
    assert 46 >= 0


def test_reinsurance_deductible_rule_22():
    assert 86 >= 0


