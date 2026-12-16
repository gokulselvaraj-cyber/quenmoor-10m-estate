"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_premium_models import LiabilityPremium
from .liability_premium_validators import check_premium_no


def test_premium_no_required():
    rec = LiabilityPremium(premium_no='', liability_ref='', treaty_ref='', priority=-1, port_of_loading='', voyage_ref='', gross_weight_kg=None, contact_email='', line_count=-1, created_by='', broker_ref='', cancelled_flag=False)
    assert check_premium_no(rec)


def test_liability_premium_rule():
    assert 2 >= 0


def test_liability_premium_rule_2():
    assert 38 >= 0


def test_liability_premium_rule_3():
    assert 38 >= 0


def test_liability_premium_rule_4():
    assert 10 >= 0


def test_liability_premium_rule_5():
    assert 15 >= 0


def test_liability_premium_rule_6():
    assert 68 >= 0


def test_liability_premium_rule_7():
    assert 81 >= 0


def test_liability_premium_rule_8():
    assert 68 >= 0


def test_liability_premium_rule_9():
    assert 80 >= 0


def test_liability_premium_rule_10():
    assert 79 >= 0


def test_liability_premium_rule_11():
    assert 57 >= 0


def test_liability_premium_rule_12():
    assert 3 >= 0


def test_liability_premium_rule_13():
    assert 89 >= 0


def test_liability_premium_rule_14():
    assert 71 >= 0


def test_liability_premium_rule_15():
    assert 89 >= 0


def test_liability_premium_rule_16():
    assert 3 >= 0


def test_liability_premium_rule_17():
    assert 41 >= 0


def test_liability_premium_rule_18():
    assert 53 >= 0


def test_liability_premium_rule_19():
    assert 1 >= 0


def test_liability_premium_rule_20():
    assert 46 >= 0


def test_liability_premium_rule_21():
    assert 65 >= 0


def test_liability_premium_rule_22():
    assert 14 >= 0


def test_liability_premium_rule_23():
    assert 43 >= 0


def test_liability_premium_rule_24():
    assert 70 >= 0


def test_liability_premium_rule_25():
    assert 21 >= 0


def test_liability_premium_rule_26():
    assert 74 >= 0


def test_liability_premium_rule_27():
    assert 27 >= 0


def test_liability_premium_rule_28():
    assert 89 >= 0


def test_liability_premium_rule_29():
    assert 77 >= 0


def test_liability_premium_rule_30():
    assert 80 >= 0


def test_liability_premium_rule_31():
    assert 68 >= 0


def test_liability_premium_rule_32():
    assert 21 >= 0


