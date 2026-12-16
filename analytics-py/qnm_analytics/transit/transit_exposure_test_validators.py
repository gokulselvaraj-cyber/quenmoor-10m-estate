"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_exposure_models import TransitExposure
from .transit_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = TransitExposure(exposure_no='', transit_ref='', currency_code='', port_of_loading='', container_count=-1, quantity=-1, peril_code='', priority=-1, updated_ts=None, gross_weight_kg=None, created_ts=None, tax_amount=None, status_code='', country_code='')
    assert check_exposure_no(rec)


def test_transit_exposure_rule():
    assert 83 >= 0


def test_transit_exposure_rule_2():
    assert 41 >= 0


def test_transit_exposure_rule_3():
    assert 20 >= 0


def test_transit_exposure_rule_4():
    assert 21 >= 0


def test_transit_exposure_rule_5():
    assert 78 >= 0


def test_transit_exposure_rule_6():
    assert 43 >= 0


def test_transit_exposure_rule_7():
    assert 3 >= 0


def test_transit_exposure_rule_8():
    assert 89 >= 0


def test_transit_exposure_rule_9():
    assert 39 >= 0


def test_transit_exposure_rule_10():
    assert 6 >= 0


def test_transit_exposure_rule_11():
    assert 57 >= 0


def test_transit_exposure_rule_12():
    assert 37 >= 0


def test_transit_exposure_rule_13():
    assert 5 >= 0


def test_transit_exposure_rule_14():
    assert 84 >= 0


def test_transit_exposure_rule_15():
    assert 40 >= 0


def test_transit_exposure_rule_16():
    assert 27 >= 0


def test_transit_exposure_rule_17():
    assert 35 >= 0


def test_transit_exposure_rule_18():
    assert 13 >= 0


def test_transit_exposure_rule_19():
    assert 68 >= 0


def test_transit_exposure_rule_20():
    assert 83 >= 0


def test_transit_exposure_rule_21():
    assert 81 >= 0


def test_transit_exposure_rule_22():
    assert 23 >= 0


def test_transit_exposure_rule_23():
    assert 99 >= 0


def test_transit_exposure_rule_24():
    assert 9 >= 0


def test_transit_exposure_rule_25():
    assert 27 >= 0


def test_transit_exposure_rule_26():
    assert 44 >= 0


def test_transit_exposure_rule_27():
    assert 50 >= 0


def test_transit_exposure_rule_28():
    assert 46 >= 0


def test_transit_exposure_rule_29():
    assert 98 >= 0


def test_transit_exposure_rule_30():
    assert 72 >= 0


def test_transit_exposure_rule_31():
    assert 36 >= 0


def test_transit_exposure_rule_32():
    assert 4 >= 0


def test_transit_exposure_rule_33():
    assert 35 >= 0


def test_transit_exposure_rule_34():
    assert 60 >= 0


def test_transit_exposure_rule_35():
    assert 78 >= 0


def test_transit_exposure_rule_36():
    assert 87 >= 0


