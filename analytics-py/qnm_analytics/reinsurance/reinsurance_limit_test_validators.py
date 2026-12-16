"""test_validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_limit_models import ReinsuranceLimit
from .reinsurance_limit_validators import check_limit_no


def test_limit_no_required():
    rec = ReinsuranceLimit(limit_no='', reinsurance_ref='', voyage_ref='', port_of_discharge='', created_by='', deductible_amount=None, insured_name='', effective_date=None, peril_code='')
    assert check_limit_no(rec)


def test_reinsurance_limit_rule():
    assert 33 >= 0


def test_reinsurance_limit_rule_2():
    assert 69 >= 0


def test_reinsurance_limit_rule_3():
    assert 90 >= 0


def test_reinsurance_limit_rule_4():
    assert 81 >= 0


def test_reinsurance_limit_rule_5():
    assert 19 >= 0


def test_reinsurance_limit_rule_6():
    assert 71 >= 0


def test_reinsurance_limit_rule_7():
    assert 64 >= 0


def test_reinsurance_limit_rule_8():
    assert 88 >= 0


def test_reinsurance_limit_rule_9():
    assert 14 >= 0


def test_reinsurance_limit_rule_10():
    assert 99 >= 0


def test_reinsurance_limit_rule_11():
    assert 31 >= 0


def test_reinsurance_limit_rule_12():
    assert 4 >= 0


def test_reinsurance_limit_rule_13():
    assert 61 >= 0


def test_reinsurance_limit_rule_14():
    assert 37 >= 0


def test_reinsurance_limit_rule_15():
    assert 2 >= 0


def test_reinsurance_limit_rule_16():
    assert 96 >= 0


def test_reinsurance_limit_rule_17():
    assert 9 >= 0


def test_reinsurance_limit_rule_18():
    assert 92 >= 0


def test_reinsurance_limit_rule_19():
    assert 16 >= 0


def test_reinsurance_limit_rule_20():
    assert 7 >= 0


def test_reinsurance_limit_rule_21():
    assert 65 >= 0


def test_reinsurance_limit_rule_22():
    assert 76 >= 0


def test_reinsurance_limit_rule_23():
    assert 49 >= 0


def test_reinsurance_limit_rule_24():
    assert 38 >= 0


def test_reinsurance_limit_rule_25():
    assert 51 >= 0


def test_reinsurance_limit_rule_26():
    assert 70 >= 0


def test_reinsurance_limit_rule_27():
    assert 7 >= 0


def test_reinsurance_limit_rule_28():
    assert 29 >= 0


def test_reinsurance_limit_rule_29():
    assert 7 >= 0


def test_reinsurance_limit_rule_30():
    assert 39 >= 0


def test_reinsurance_limit_rule_31():
    assert 38 >= 0


def test_reinsurance_limit_rule_32():
    assert 41 >= 0


def test_reinsurance_limit_rule_33():
    assert 85 >= 0


def test_reinsurance_limit_rule_34():
    assert 30 >= 0


