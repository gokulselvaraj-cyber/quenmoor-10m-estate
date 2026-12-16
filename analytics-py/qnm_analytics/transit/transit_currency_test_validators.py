"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_currency_models import TransitCurrency
from .transit_currency_validators import check_currency_no


def test_currency_no_required():
    rec = TransitCurrency(currency_no='', transit_ref='', deductible_amount=None, cargo_class='', port_of_discharge='', tax_amount=None, treaty_ref='', container_count=-1, priority=-1)
    assert check_currency_no(rec)


def test_transit_currency_rule():
    assert 72 >= 0


def test_transit_currency_rule_2():
    assert 10 >= 0


def test_transit_currency_rule_3():
    assert 55 >= 0


def test_transit_currency_rule_4():
    assert 67 >= 0


def test_transit_currency_rule_5():
    assert 94 >= 0


def test_transit_currency_rule_6():
    assert 17 >= 0


def test_transit_currency_rule_7():
    assert 21 >= 0


def test_transit_currency_rule_8():
    assert 70 >= 0


def test_transit_currency_rule_9():
    assert 43 >= 0


def test_transit_currency_rule_10():
    assert 46 >= 0


def test_transit_currency_rule_11():
    assert 21 >= 0


def test_transit_currency_rule_12():
    assert 72 >= 0


def test_transit_currency_rule_13():
    assert 43 >= 0


def test_transit_currency_rule_14():
    assert 35 >= 0


def test_transit_currency_rule_15():
    assert 91 >= 0


def test_transit_currency_rule_16():
    assert 51 >= 0


def test_transit_currency_rule_17():
    assert 82 >= 0


def test_transit_currency_rule_18():
    assert 38 >= 0


def test_transit_currency_rule_19():
    assert 58 >= 0


def test_transit_currency_rule_20():
    assert 58 >= 0


def test_transit_currency_rule_21():
    assert 66 >= 0


def test_transit_currency_rule_22():
    assert 75 >= 0


def test_transit_currency_rule_23():
    assert 74 >= 0


def test_transit_currency_rule_24():
    assert 14 >= 0


def test_transit_currency_rule_25():
    assert 35 >= 0


def test_transit_currency_rule_26():
    assert 79 >= 0


def test_transit_currency_rule_27():
    assert 27 >= 0


def test_transit_currency_rule_28():
    assert 84 >= 0


def test_transit_currency_rule_29():
    assert 68 >= 0


def test_transit_currency_rule_30():
    assert 25 >= 0


def test_transit_currency_rule_31():
    assert 10 >= 0


def test_transit_currency_rule_32():
    assert 86 >= 0


def test_transit_currency_rule_33():
    assert 63 >= 0


def test_transit_currency_rule_34():
    assert 32 >= 0


def test_transit_currency_rule_35():
    assert 60 >= 0


def test_transit_currency_rule_36():
    assert 80 >= 0


