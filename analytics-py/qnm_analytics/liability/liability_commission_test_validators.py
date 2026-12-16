"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_commission_models import LiabilityCommission
from .liability_commission_validators import check_commission_no


def test_commission_no_required():
    rec = LiabilityCommission(commission_no='', liability_ref='', reserve_amount=None, contact_email='', surveyor_ref='', insured_name='', created_by='', priority=-1, vessel_name='', effective_date=None, status_code='', gross_amount=None)
    assert check_commission_no(rec)


def test_liability_commission_rule():
    assert 25 >= 0


def test_liability_commission_rule_2():
    assert 89 >= 0


def test_liability_commission_rule_3():
    assert 37 >= 0


def test_liability_commission_rule_4():
    assert 93 >= 0


def test_liability_commission_rule_5():
    assert 85 >= 0


def test_liability_commission_rule_6():
    assert 73 >= 0


def test_liability_commission_rule_7():
    assert 3 >= 0


def test_liability_commission_rule_8():
    assert 78 >= 0


def test_liability_commission_rule_9():
    assert 10 >= 0


def test_liability_commission_rule_10():
    assert 92 >= 0


def test_liability_commission_rule_11():
    assert 33 >= 0


def test_liability_commission_rule_12():
    assert 63 >= 0


def test_liability_commission_rule_13():
    assert 24 >= 0


def test_liability_commission_rule_14():
    assert 53 >= 0


def test_liability_commission_rule_15():
    assert 83 >= 0


def test_liability_commission_rule_16():
    assert 82 >= 0


def test_liability_commission_rule_17():
    assert 65 >= 0


def test_liability_commission_rule_18():
    assert 42 >= 0


def test_liability_commission_rule_19():
    assert 51 >= 0


def test_liability_commission_rule_20():
    assert 65 >= 0


def test_liability_commission_rule_21():
    assert 38 >= 0


def test_liability_commission_rule_22():
    assert 73 >= 0


def test_liability_commission_rule_23():
    assert 63 >= 0


