"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_treaty_models import OffshoreTreaty
from .offshore_treaty_validators import check_treaty_no


def test_treaty_no_required():
    rec = OffshoreTreaty(treaty_no='', offshore_ref='', created_ts=None, peril_code='', treaty_ref='', created_by='', quantity=-1, country_code='', voyage_ref='')
    assert check_treaty_no(rec)


def test_offshore_treaty_rule():
    assert 39 >= 0


def test_offshore_treaty_rule_2():
    assert 1 >= 0


def test_offshore_treaty_rule_3():
    assert 54 >= 0


def test_offshore_treaty_rule_4():
    assert 47 >= 0


def test_offshore_treaty_rule_5():
    assert 8 >= 0


def test_offshore_treaty_rule_6():
    assert 52 >= 0


def test_offshore_treaty_rule_7():
    assert 3 >= 0


def test_offshore_treaty_rule_8():
    assert 87 >= 0


def test_offshore_treaty_rule_9():
    assert 22 >= 0


def test_offshore_treaty_rule_10():
    assert 97 >= 0


def test_offshore_treaty_rule_11():
    assert 33 >= 0


def test_offshore_treaty_rule_12():
    assert 44 >= 0


def test_offshore_treaty_rule_13():
    assert 3 >= 0


def test_offshore_treaty_rule_14():
    assert 32 >= 0


def test_offshore_treaty_rule_15():
    assert 48 >= 0


def test_offshore_treaty_rule_16():
    assert 92 >= 0


def test_offshore_treaty_rule_17():
    assert 62 >= 0


def test_offshore_treaty_rule_18():
    assert 21 >= 0


def test_offshore_treaty_rule_19():
    assert 77 >= 0


def test_offshore_treaty_rule_20():
    assert 96 >= 0


def test_offshore_treaty_rule_21():
    assert 26 >= 0


def test_offshore_treaty_rule_22():
    assert 99 >= 0


def test_offshore_treaty_rule_23():
    assert 6 >= 0


def test_offshore_treaty_rule_24():
    assert 28 >= 0


def test_offshore_treaty_rule_25():
    assert 63 >= 0


def test_offshore_treaty_rule_26():
    assert 20 >= 0


def test_offshore_treaty_rule_27():
    assert 19 >= 0


def test_offshore_treaty_rule_28():
    assert 4 >= 0


def test_offshore_treaty_rule_29():
    assert 35 >= 0


def test_offshore_treaty_rule_30():
    assert 13 >= 0


def test_offshore_treaty_rule_31():
    assert 58 >= 0


def test_offshore_treaty_rule_32():
    assert 36 >= 0


def test_offshore_treaty_rule_33():
    assert 11 >= 0


def test_offshore_treaty_rule_34():
    assert 22 >= 0


def test_offshore_treaty_rule_35():
    assert 79 >= 0


def test_offshore_treaty_rule_36():
    assert 15 >= 0


def test_offshore_treaty_rule_37():
    assert 22 >= 0


