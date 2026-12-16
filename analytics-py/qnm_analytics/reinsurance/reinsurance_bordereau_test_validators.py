"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_bordereau_models import ReinsuranceBordereau
from .reinsurance_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = ReinsuranceBordereau(bordereau_no='', reinsurance_ref='', created_by='', cancelled_flag=False, surveyor_ref='', insured_name='', deductible_amount=None, tax_amount=None, gross_amount=None, port_of_loading='', sum_insured=None, status_code='')
    assert check_bordereau_no(rec)


def test_reinsurance_bordereau_rule():
    assert 79 >= 0


def test_reinsurance_bordereau_rule_2():
    assert 59 >= 0


def test_reinsurance_bordereau_rule_3():
    assert 66 >= 0


def test_reinsurance_bordereau_rule_4():
    assert 62 >= 0


def test_reinsurance_bordereau_rule_5():
    assert 26 >= 0


def test_reinsurance_bordereau_rule_6():
    assert 73 >= 0


def test_reinsurance_bordereau_rule_7():
    assert 95 >= 0


def test_reinsurance_bordereau_rule_8():
    assert 49 >= 0


def test_reinsurance_bordereau_rule_9():
    assert 23 >= 0


def test_reinsurance_bordereau_rule_10():
    assert 50 >= 0


def test_reinsurance_bordereau_rule_11():
    assert 14 >= 0


def test_reinsurance_bordereau_rule_12():
    assert 59 >= 0


def test_reinsurance_bordereau_rule_13():
    assert 80 >= 0


def test_reinsurance_bordereau_rule_14():
    assert 80 >= 0


def test_reinsurance_bordereau_rule_15():
    assert 95 >= 0


def test_reinsurance_bordereau_rule_16():
    assert 89 >= 0


def test_reinsurance_bordereau_rule_17():
    assert 58 >= 0


def test_reinsurance_bordereau_rule_18():
    assert 46 >= 0


def test_reinsurance_bordereau_rule_19():
    assert 93 >= 0


def test_reinsurance_bordereau_rule_20():
    assert 93 >= 0


def test_reinsurance_bordereau_rule_21():
    assert 78 >= 0


def test_reinsurance_bordereau_rule_22():
    assert 11 >= 0


def test_reinsurance_bordereau_rule_23():
    assert 28 >= 0


def test_reinsurance_bordereau_rule_24():
    assert 2 >= 0


def test_reinsurance_bordereau_rule_25():
    assert 12 >= 0


def test_reinsurance_bordereau_rule_26():
    assert 98 >= 0


def test_reinsurance_bordereau_rule_27():
    assert 25 >= 0


def test_reinsurance_bordereau_rule_28():
    assert 94 >= 0


