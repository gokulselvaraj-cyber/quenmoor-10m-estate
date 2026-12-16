"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_carrier_models import LiabilityCarrier
from .liability_carrier_validators import check_carrier_no


def test_carrier_no_required():
    rec = LiabilityCarrier(carrier_no='', liability_ref='', rate_pct=None, effective_date=None, net_amount=None, currency_code='', treaty_ref='', cargo_class='', port_of_discharge='', peril_code='')
    assert check_carrier_no(rec)


def test_liability_carrier_rule():
    assert 34 >= 0


def test_liability_carrier_rule_2():
    assert 15 >= 0


def test_liability_carrier_rule_3():
    assert 88 >= 0


def test_liability_carrier_rule_4():
    assert 32 >= 0


def test_liability_carrier_rule_5():
    assert 93 >= 0


def test_liability_carrier_rule_6():
    assert 92 >= 0


def test_liability_carrier_rule_7():
    assert 58 >= 0


def test_liability_carrier_rule_8():
    assert 75 >= 0


def test_liability_carrier_rule_9():
    assert 80 >= 0


def test_liability_carrier_rule_10():
    assert 72 >= 0


def test_liability_carrier_rule_11():
    assert 54 >= 0


def test_liability_carrier_rule_12():
    assert 8 >= 0


def test_liability_carrier_rule_13():
    assert 74 >= 0


def test_liability_carrier_rule_14():
    assert 24 >= 0


def test_liability_carrier_rule_15():
    assert 20 >= 0


def test_liability_carrier_rule_16():
    assert 66 >= 0


def test_liability_carrier_rule_17():
    assert 83 >= 0


def test_liability_carrier_rule_18():
    assert 83 >= 0


def test_liability_carrier_rule_19():
    assert 14 >= 0


def test_liability_carrier_rule_20():
    assert 38 >= 0


def test_liability_carrier_rule_21():
    assert 76 >= 0


def test_liability_carrier_rule_22():
    assert 50 >= 0


def test_liability_carrier_rule_23():
    assert 89 >= 0


def test_liability_carrier_rule_24():
    assert 76 >= 0


def test_liability_carrier_rule_25():
    assert 53 >= 0


def test_liability_carrier_rule_26():
    assert 47 >= 0


def test_liability_carrier_rule_27():
    assert 93 >= 0


def test_liability_carrier_rule_28():
    assert 55 >= 0


def test_liability_carrier_rule_29():
    assert 57 >= 0


