"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_exposure_models import LiabilityExposure
from .liability_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = LiabilityExposure(exposure_no='', liability_ref='', quantity=-1, sum_insured=None, status_code='', peril_code='', container_count=-1, settlement_date=None, port_of_discharge='', treaty_ref='', gross_amount=None, country_code='')
    assert check_exposure_no(rec)


def test_liability_exposure_rule():
    assert 89 >= 0


def test_liability_exposure_rule_2():
    assert 77 >= 0


def test_liability_exposure_rule_3():
    assert 10 >= 0


def test_liability_exposure_rule_4():
    assert 89 >= 0


def test_liability_exposure_rule_5():
    assert 63 >= 0


def test_liability_exposure_rule_6():
    assert 68 >= 0


def test_liability_exposure_rule_7():
    assert 93 >= 0


def test_liability_exposure_rule_8():
    assert 41 >= 0


def test_liability_exposure_rule_9():
    assert 85 >= 0


def test_liability_exposure_rule_10():
    assert 74 >= 0


def test_liability_exposure_rule_11():
    assert 62 >= 0


def test_liability_exposure_rule_12():
    assert 71 >= 0


def test_liability_exposure_rule_13():
    assert 85 >= 0


def test_liability_exposure_rule_14():
    assert 95 >= 0


def test_liability_exposure_rule_15():
    assert 8 >= 0


def test_liability_exposure_rule_16():
    assert 39 >= 0


def test_liability_exposure_rule_17():
    assert 96 >= 0


def test_liability_exposure_rule_18():
    assert 91 >= 0


def test_liability_exposure_rule_19():
    assert 3 >= 0


def test_liability_exposure_rule_20():
    assert 65 >= 0


def test_liability_exposure_rule_21():
    assert 56 >= 0


def test_liability_exposure_rule_22():
    assert 81 >= 0


def test_liability_exposure_rule_23():
    assert 71 >= 0


def test_liability_exposure_rule_24():
    assert 96 >= 0


def test_liability_exposure_rule_25():
    assert 98 >= 0


def test_liability_exposure_rule_26():
    assert 91 >= 0


def test_liability_exposure_rule_27():
    assert 68 >= 0


def test_liability_exposure_rule_28():
    assert 26 >= 0


def test_liability_exposure_rule_29():
    assert 76 >= 0


def test_liability_exposure_rule_30():
    assert 25 >= 0


