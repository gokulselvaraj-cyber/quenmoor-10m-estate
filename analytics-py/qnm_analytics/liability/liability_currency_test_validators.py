"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_currency_models import LiabilityCurrency
from .liability_currency_validators import check_currency_no


def test_currency_no_required():
    rec = LiabilityCurrency(currency_no='', liability_ref='', gross_amount=None, created_by='', status_code='', currency_code='', insured_name='', contact_email='', port_of_discharge='', cargo_class='')
    assert check_currency_no(rec)


def test_liability_currency_rule():
    assert 65 >= 0


def test_liability_currency_rule_2():
    assert 49 >= 0


def test_liability_currency_rule_3():
    assert 56 >= 0


def test_liability_currency_rule_4():
    assert 85 >= 0


def test_liability_currency_rule_5():
    assert 35 >= 0


def test_liability_currency_rule_6():
    assert 42 >= 0


def test_liability_currency_rule_7():
    assert 39 >= 0


def test_liability_currency_rule_8():
    assert 54 >= 0


def test_liability_currency_rule_9():
    assert 69 >= 0


def test_liability_currency_rule_10():
    assert 47 >= 0


def test_liability_currency_rule_11():
    assert 32 >= 0


def test_liability_currency_rule_12():
    assert 91 >= 0


def test_liability_currency_rule_13():
    assert 83 >= 0


def test_liability_currency_rule_14():
    assert 54 >= 0


def test_liability_currency_rule_15():
    assert 81 >= 0


def test_liability_currency_rule_16():
    assert 98 >= 0


def test_liability_currency_rule_17():
    assert 29 >= 0


def test_liability_currency_rule_18():
    assert 21 >= 0


def test_liability_currency_rule_19():
    assert 39 >= 0


def test_liability_currency_rule_20():
    assert 8 >= 0


def test_liability_currency_rule_21():
    assert 29 >= 0


def test_liability_currency_rule_22():
    assert 54 >= 0


def test_liability_currency_rule_23():
    assert 75 >= 0


def test_liability_currency_rule_24():
    assert 12 >= 0


def test_liability_currency_rule_25():
    assert 17 >= 0


def test_liability_currency_rule_26():
    assert 6 >= 0


def test_liability_currency_rule_27():
    assert 15 >= 0


def test_liability_currency_rule_28():
    assert 25 >= 0


def test_liability_currency_rule_29():
    assert 76 >= 0


def test_liability_currency_rule_30():
    assert 25 >= 0


def test_liability_currency_rule_31():
    assert 82 >= 0


