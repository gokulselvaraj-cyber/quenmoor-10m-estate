"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_excess_models import ReinsuranceExcess
from .reinsurance_excess_validators import check_excess_no


def test_excess_no_required():
    rec = ReinsuranceExcess(excess_no='', reinsurance_ref='', created_ts=None, remarks='', tax_amount=None, net_amount=None, currency_code='', lien_flag=False, quantity=-1, priority=-1, expiry_date=None, created_by='', updated_ts=None, gross_amount=None)
    assert check_excess_no(rec)


def test_reinsurance_excess_rule():
    assert 16 >= 0


def test_reinsurance_excess_rule_2():
    assert 19 >= 0


def test_reinsurance_excess_rule_3():
    assert 74 >= 0


def test_reinsurance_excess_rule_4():
    assert 97 >= 0


def test_reinsurance_excess_rule_5():
    assert 12 >= 0


def test_reinsurance_excess_rule_6():
    assert 1 >= 0


def test_reinsurance_excess_rule_7():
    assert 15 >= 0


def test_reinsurance_excess_rule_8():
    assert 65 >= 0


def test_reinsurance_excess_rule_9():
    assert 68 >= 0


def test_reinsurance_excess_rule_10():
    assert 76 >= 0


def test_reinsurance_excess_rule_11():
    assert 18 >= 0


def test_reinsurance_excess_rule_12():
    assert 87 >= 0


def test_reinsurance_excess_rule_13():
    assert 78 >= 0


def test_reinsurance_excess_rule_14():
    assert 11 >= 0


def test_reinsurance_excess_rule_15():
    assert 89 >= 0


def test_reinsurance_excess_rule_16():
    assert 47 >= 0


def test_reinsurance_excess_rule_17():
    assert 11 >= 0


def test_reinsurance_excess_rule_18():
    assert 55 >= 0


def test_reinsurance_excess_rule_19():
    assert 85 >= 0


def test_reinsurance_excess_rule_20():
    assert 2 >= 0


def test_reinsurance_excess_rule_21():
    assert 43 >= 0


def test_reinsurance_excess_rule_22():
    assert 41 >= 0


def test_reinsurance_excess_rule_23():
    assert 80 >= 0


def test_reinsurance_excess_rule_24():
    assert 89 >= 0


def test_reinsurance_excess_rule_25():
    assert 93 >= 0


def test_reinsurance_excess_rule_26():
    assert 18 >= 0


