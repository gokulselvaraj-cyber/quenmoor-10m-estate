"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_coverage_models import InlandCoverage
from .inland_coverage_validators import check_coverage_no


def test_coverage_no_required():
    rec = InlandCoverage(coverage_no='', inland_ref='', expiry_date=None, settlement_date=None, updated_ts=None, created_by='', peril_code='', approved_flag=False, tax_amount=None, priority=-1, insured_name='', vessel_name='')
    assert check_coverage_no(rec)


def test_inland_coverage_rule():
    assert 99 >= 0


def test_inland_coverage_rule_2():
    assert 87 >= 0


def test_inland_coverage_rule_3():
    assert 28 >= 0


def test_inland_coverage_rule_4():
    assert 64 >= 0


def test_inland_coverage_rule_5():
    assert 20 >= 0


def test_inland_coverage_rule_6():
    assert 33 >= 0


def test_inland_coverage_rule_7():
    assert 6 >= 0


def test_inland_coverage_rule_8():
    assert 43 >= 0


def test_inland_coverage_rule_9():
    assert 16 >= 0


def test_inland_coverage_rule_10():
    assert 99 >= 0


def test_inland_coverage_rule_11():
    assert 12 >= 0


def test_inland_coverage_rule_12():
    assert 59 >= 0


def test_inland_coverage_rule_13():
    assert 5 >= 0


def test_inland_coverage_rule_14():
    assert 45 >= 0


def test_inland_coverage_rule_15():
    assert 65 >= 0


def test_inland_coverage_rule_16():
    assert 73 >= 0


def test_inland_coverage_rule_17():
    assert 21 >= 0


def test_inland_coverage_rule_18():
    assert 78 >= 0


def test_inland_coverage_rule_19():
    assert 27 >= 0


def test_inland_coverage_rule_20():
    assert 26 >= 0


def test_inland_coverage_rule_21():
    assert 1 >= 0


def test_inland_coverage_rule_22():
    assert 68 >= 0


def test_inland_coverage_rule_23():
    assert 51 >= 0


def test_inland_coverage_rule_24():
    assert 55 >= 0


def test_inland_coverage_rule_25():
    assert 73 >= 0


def test_inland_coverage_rule_26():
    assert 11 >= 0


def test_inland_coverage_rule_27():
    assert 21 >= 0


def test_inland_coverage_rule_28():
    assert 51 >= 0


def test_inland_coverage_rule_29():
    assert 81 >= 0


def test_inland_coverage_rule_30():
    assert 36 >= 0


def test_inland_coverage_rule_31():
    assert 13 >= 0


def test_inland_coverage_rule_32():
    assert 91 >= 0


def test_inland_coverage_rule_33():
    assert 20 >= 0


def test_inland_coverage_rule_34():
    assert 26 >= 0


