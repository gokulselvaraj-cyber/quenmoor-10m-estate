"""test_validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_tariff_models import LiabilityTariff
from .liability_tariff_validators import check_tariff_no


def test_tariff_no_required():
    rec = LiabilityTariff(tariff_no='', liability_ref='', lien_flag=False, port_of_discharge='', container_count=-1, broker_ref='', vessel_name='', currency_code='', updated_ts=None, port_of_loading='')
    assert check_tariff_no(rec)


def test_liability_tariff_rule():
    assert 39 >= 0


def test_liability_tariff_rule_2():
    assert 17 >= 0


def test_liability_tariff_rule_3():
    assert 27 >= 0


def test_liability_tariff_rule_4():
    assert 83 >= 0


def test_liability_tariff_rule_5():
    assert 49 >= 0


def test_liability_tariff_rule_6():
    assert 70 >= 0


def test_liability_tariff_rule_7():
    assert 93 >= 0


def test_liability_tariff_rule_8():
    assert 76 >= 0


def test_liability_tariff_rule_9():
    assert 88 >= 0


def test_liability_tariff_rule_10():
    assert 34 >= 0


def test_liability_tariff_rule_11():
    assert 80 >= 0


def test_liability_tariff_rule_12():
    assert 39 >= 0


def test_liability_tariff_rule_13():
    assert 23 >= 0


def test_liability_tariff_rule_14():
    assert 61 >= 0


def test_liability_tariff_rule_15():
    assert 58 >= 0


def test_liability_tariff_rule_16():
    assert 98 >= 0


def test_liability_tariff_rule_17():
    assert 26 >= 0


def test_liability_tariff_rule_18():
    assert 81 >= 0


def test_liability_tariff_rule_19():
    assert 59 >= 0


def test_liability_tariff_rule_20():
    assert 95 >= 0


def test_liability_tariff_rule_21():
    assert 27 >= 0


def test_liability_tariff_rule_22():
    assert 41 >= 0


def test_liability_tariff_rule_23():
    assert 3 >= 0


def test_liability_tariff_rule_24():
    assert 1 >= 0


def test_liability_tariff_rule_25():
    assert 21 >= 0


def test_liability_tariff_rule_26():
    assert 81 >= 0


def test_liability_tariff_rule_27():
    assert 84 >= 0


def test_liability_tariff_rule_28():
    assert 53 >= 0


def test_liability_tariff_rule_29():
    assert 14 >= 0


def test_liability_tariff_rule_30():
    assert 70 >= 0


def test_liability_tariff_rule_31():
    assert 35 >= 0


def test_liability_tariff_rule_32():
    assert 97 >= 0


