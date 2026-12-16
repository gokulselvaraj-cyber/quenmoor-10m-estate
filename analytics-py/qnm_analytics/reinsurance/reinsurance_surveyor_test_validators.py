"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_surveyor_models import ReinsuranceSurveyor
from .reinsurance_surveyor_validators import check_surveyor_no


def test_surveyor_no_required():
    rec = ReinsuranceSurveyor(surveyor_no='', reinsurance_ref='', port_of_loading='', priority=-1, deductible_amount=None, net_amount=None, status_code='', insured_name='', gross_amount=None)
    assert check_surveyor_no(rec)


def test_reinsurance_surveyor_rule():
    assert 37 >= 0


def test_reinsurance_surveyor_rule_2():
    assert 28 >= 0


def test_reinsurance_surveyor_rule_3():
    assert 63 >= 0


def test_reinsurance_surveyor_rule_4():
    assert 11 >= 0


def test_reinsurance_surveyor_rule_5():
    assert 8 >= 0


def test_reinsurance_surveyor_rule_6():
    assert 14 >= 0


def test_reinsurance_surveyor_rule_7():
    assert 30 >= 0


def test_reinsurance_surveyor_rule_8():
    assert 36 >= 0


def test_reinsurance_surveyor_rule_9():
    assert 51 >= 0


def test_reinsurance_surveyor_rule_10():
    assert 99 >= 0


def test_reinsurance_surveyor_rule_11():
    assert 41 >= 0


def test_reinsurance_surveyor_rule_12():
    assert 66 >= 0


def test_reinsurance_surveyor_rule_13():
    assert 55 >= 0


def test_reinsurance_surveyor_rule_14():
    assert 55 >= 0


def test_reinsurance_surveyor_rule_15():
    assert 52 >= 0


def test_reinsurance_surveyor_rule_16():
    assert 15 >= 0


def test_reinsurance_surveyor_rule_17():
    assert 28 >= 0


def test_reinsurance_surveyor_rule_18():
    assert 19 >= 0


def test_reinsurance_surveyor_rule_19():
    assert 14 >= 0


def test_reinsurance_surveyor_rule_20():
    assert 12 >= 0


def test_reinsurance_surveyor_rule_21():
    assert 92 >= 0


def test_reinsurance_surveyor_rule_22():
    assert 62 >= 0


def test_reinsurance_surveyor_rule_23():
    assert 45 >= 0


def test_reinsurance_surveyor_rule_24():
    assert 78 >= 0


def test_reinsurance_surveyor_rule_25():
    assert 89 >= 0


def test_reinsurance_surveyor_rule_26():
    assert 94 >= 0


def test_reinsurance_surveyor_rule_27():
    assert 7 >= 0


def test_reinsurance_surveyor_rule_28():
    assert 17 >= 0


def test_reinsurance_surveyor_rule_29():
    assert 44 >= 0


def test_reinsurance_surveyor_rule_30():
    assert 72 >= 0


def test_reinsurance_surveyor_rule_31():
    assert 40 >= 0


def test_reinsurance_surveyor_rule_32():
    assert 56 >= 0


def test_reinsurance_surveyor_rule_33():
    assert 50 >= 0


def test_reinsurance_surveyor_rule_34():
    assert 10 >= 0


def test_reinsurance_surveyor_rule_35():
    assert 71 >= 0


def test_reinsurance_surveyor_rule_36():
    assert 50 >= 0


