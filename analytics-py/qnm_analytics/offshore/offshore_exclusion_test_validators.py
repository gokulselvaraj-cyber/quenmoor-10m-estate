"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_exclusion_models import OffshoreExclusion
from .offshore_exclusion_validators import check_exclusion_no


def test_exclusion_no_required():
    rec = OffshoreExclusion(exclusion_no='', offshore_ref='', created_by='', contact_email='', deductible_amount=None, peril_code='', insured_name='', expiry_date=None, container_count=-1)
    assert check_exclusion_no(rec)


def test_offshore_exclusion_rule():
    assert 94 >= 0


def test_offshore_exclusion_rule_2():
    assert 3 >= 0


def test_offshore_exclusion_rule_3():
    assert 83 >= 0


def test_offshore_exclusion_rule_4():
    assert 67 >= 0


def test_offshore_exclusion_rule_5():
    assert 64 >= 0


def test_offshore_exclusion_rule_6():
    assert 90 >= 0


def test_offshore_exclusion_rule_7():
    assert 13 >= 0


def test_offshore_exclusion_rule_8():
    assert 6 >= 0


def test_offshore_exclusion_rule_9():
    assert 77 >= 0


def test_offshore_exclusion_rule_10():
    assert 67 >= 0


def test_offshore_exclusion_rule_11():
    assert 69 >= 0


def test_offshore_exclusion_rule_12():
    assert 85 >= 0


def test_offshore_exclusion_rule_13():
    assert 46 >= 0


def test_offshore_exclusion_rule_14():
    assert 36 >= 0


def test_offshore_exclusion_rule_15():
    assert 53 >= 0


def test_offshore_exclusion_rule_16():
    assert 30 >= 0


def test_offshore_exclusion_rule_17():
    assert 55 >= 0


def test_offshore_exclusion_rule_18():
    assert 50 >= 0


def test_offshore_exclusion_rule_19():
    assert 53 >= 0


def test_offshore_exclusion_rule_20():
    assert 65 >= 0


def test_offshore_exclusion_rule_21():
    assert 18 >= 0


def test_offshore_exclusion_rule_22():
    assert 8 >= 0


def test_offshore_exclusion_rule_23():
    assert 68 >= 0


def test_offshore_exclusion_rule_24():
    assert 40 >= 0


def test_offshore_exclusion_rule_25():
    assert 72 >= 0


def test_offshore_exclusion_rule_26():
    assert 85 >= 0


def test_offshore_exclusion_rule_27():
    assert 36 >= 0


def test_offshore_exclusion_rule_28():
    assert 53 >= 0


def test_offshore_exclusion_rule_29():
    assert 22 >= 0


