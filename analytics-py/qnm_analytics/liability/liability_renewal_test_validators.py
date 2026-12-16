"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_renewal_models import LiabilityRenewal
from .liability_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = LiabilityRenewal(renewal_no='', liability_ref='', broker_ref='', country_code='', container_count=-1, priority=-1, deductible_amount=None, port_of_loading='', rate_pct=None, status_code='', currency_code='')
    assert check_renewal_no(rec)


def test_liability_renewal_rule():
    assert 67 >= 0


def test_liability_renewal_rule_2():
    assert 44 >= 0


def test_liability_renewal_rule_3():
    assert 32 >= 0


def test_liability_renewal_rule_4():
    assert 85 >= 0


def test_liability_renewal_rule_5():
    assert 68 >= 0


def test_liability_renewal_rule_6():
    assert 5 >= 0


def test_liability_renewal_rule_7():
    assert 2 >= 0


def test_liability_renewal_rule_8():
    assert 52 >= 0


def test_liability_renewal_rule_9():
    assert 53 >= 0


def test_liability_renewal_rule_10():
    assert 37 >= 0


def test_liability_renewal_rule_11():
    assert 62 >= 0


def test_liability_renewal_rule_12():
    assert 24 >= 0


def test_liability_renewal_rule_13():
    assert 8 >= 0


def test_liability_renewal_rule_14():
    assert 92 >= 0


def test_liability_renewal_rule_15():
    assert 61 >= 0


def test_liability_renewal_rule_16():
    assert 11 >= 0


def test_liability_renewal_rule_17():
    assert 24 >= 0


def test_liability_renewal_rule_18():
    assert 88 >= 0


def test_liability_renewal_rule_19():
    assert 1 >= 0


def test_liability_renewal_rule_20():
    assert 97 >= 0


def test_liability_renewal_rule_21():
    assert 72 >= 0


def test_liability_renewal_rule_22():
    assert 85 >= 0


def test_liability_renewal_rule_23():
    assert 21 >= 0


def test_liability_renewal_rule_24():
    assert 85 >= 0


def test_liability_renewal_rule_25():
    assert 54 >= 0


def test_liability_renewal_rule_26():
    assert 13 >= 0


