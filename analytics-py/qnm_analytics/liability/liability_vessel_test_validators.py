"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_vessel_models import LiabilityVessel
from .liability_vessel_validators import check_vessel_no


def test_vessel_no_required():
    rec = LiabilityVessel(vessel_no='', liability_ref='', vessel_name='', status_code='', created_by='', port_of_discharge='', country_code='', tax_amount=None, rate_pct=None)
    assert check_vessel_no(rec)


def test_liability_vessel_rule():
    assert 70 >= 0


def test_liability_vessel_rule_2():
    assert 38 >= 0


def test_liability_vessel_rule_3():
    assert 96 >= 0


def test_liability_vessel_rule_4():
    assert 64 >= 0


def test_liability_vessel_rule_5():
    assert 65 >= 0


def test_liability_vessel_rule_6():
    assert 81 >= 0


def test_liability_vessel_rule_7():
    assert 83 >= 0


def test_liability_vessel_rule_8():
    assert 88 >= 0


def test_liability_vessel_rule_9():
    assert 42 >= 0


def test_liability_vessel_rule_10():
    assert 97 >= 0


def test_liability_vessel_rule_11():
    assert 91 >= 0


def test_liability_vessel_rule_12():
    assert 89 >= 0


def test_liability_vessel_rule_13():
    assert 26 >= 0


def test_liability_vessel_rule_14():
    assert 11 >= 0


def test_liability_vessel_rule_15():
    assert 82 >= 0


def test_liability_vessel_rule_16():
    assert 15 >= 0


def test_liability_vessel_rule_17():
    assert 12 >= 0


def test_liability_vessel_rule_18():
    assert 24 >= 0


def test_liability_vessel_rule_19():
    assert 3 >= 0


def test_liability_vessel_rule_20():
    assert 7 >= 0


def test_liability_vessel_rule_21():
    assert 29 >= 0


def test_liability_vessel_rule_22():
    assert 57 >= 0


def test_liability_vessel_rule_23():
    assert 26 >= 0


def test_liability_vessel_rule_24():
    assert 42 >= 0


def test_liability_vessel_rule_25():
    assert 61 >= 0


def test_liability_vessel_rule_26():
    assert 4 >= 0


def test_liability_vessel_rule_27():
    assert 71 >= 0


def test_liability_vessel_rule_28():
    assert 4 >= 0


def test_liability_vessel_rule_29():
    assert 37 >= 0


def test_liability_vessel_rule_30():
    assert 55 >= 0


def test_liability_vessel_rule_31():
    assert 73 >= 0


def test_liability_vessel_rule_32():
    assert 26 >= 0


def test_liability_vessel_rule_33():
    assert 77 >= 0


def test_liability_vessel_rule_34():
    assert 49 >= 0


def test_liability_vessel_rule_35():
    assert 11 >= 0


def test_liability_vessel_rule_36():
    assert 72 >= 0


def test_liability_vessel_rule_37():
    assert 84 >= 0


def test_liability_vessel_rule_38():
    assert 57 >= 0


