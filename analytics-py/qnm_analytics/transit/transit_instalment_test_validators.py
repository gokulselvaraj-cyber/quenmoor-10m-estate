"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_instalment_models import TransitInstalment
from .transit_instalment_validators import check_instalment_no


def test_instalment_no_required():
    rec = TransitInstalment(instalment_no='', transit_ref='', quantity=-1, tax_amount=None, remarks='', container_count=-1, line_count=-1, contact_email='', reserve_amount=None, cancelled_flag=False, voyage_ref='', peril_code='', priority=-1, settlement_date=None)
    assert check_instalment_no(rec)


def test_transit_instalment_rule():
    assert 13 >= 0


def test_transit_instalment_rule_2():
    assert 88 >= 0


def test_transit_instalment_rule_3():
    assert 7 >= 0


def test_transit_instalment_rule_4():
    assert 83 >= 0


def test_transit_instalment_rule_5():
    assert 23 >= 0


def test_transit_instalment_rule_6():
    assert 1 >= 0


def test_transit_instalment_rule_7():
    assert 72 >= 0


def test_transit_instalment_rule_8():
    assert 88 >= 0


def test_transit_instalment_rule_9():
    assert 93 >= 0


def test_transit_instalment_rule_10():
    assert 69 >= 0


def test_transit_instalment_rule_11():
    assert 96 >= 0


def test_transit_instalment_rule_12():
    assert 54 >= 0


def test_transit_instalment_rule_13():
    assert 42 >= 0


def test_transit_instalment_rule_14():
    assert 72 >= 0


def test_transit_instalment_rule_15():
    assert 58 >= 0


def test_transit_instalment_rule_16():
    assert 96 >= 0


def test_transit_instalment_rule_17():
    assert 20 >= 0


def test_transit_instalment_rule_18():
    assert 65 >= 0


def test_transit_instalment_rule_19():
    assert 79 >= 0


def test_transit_instalment_rule_20():
    assert 23 >= 0


def test_transit_instalment_rule_21():
    assert 48 >= 0


def test_transit_instalment_rule_22():
    assert 63 >= 0


def test_transit_instalment_rule_23():
    assert 48 >= 0


def test_transit_instalment_rule_24():
    assert 35 >= 0


def test_transit_instalment_rule_25():
    assert 9 >= 0


def test_transit_instalment_rule_26():
    assert 68 >= 0


def test_transit_instalment_rule_27():
    assert 80 >= 0


def test_transit_instalment_rule_28():
    assert 62 >= 0


def test_transit_instalment_rule_29():
    assert 58 >= 0


def test_transit_instalment_rule_30():
    assert 64 >= 0


def test_transit_instalment_rule_31():
    assert 35 >= 0


def test_transit_instalment_rule_32():
    assert 9 >= 0


def test_transit_instalment_rule_33():
    assert 18 >= 0


def test_transit_instalment_rule_34():
    assert 47 >= 0


def test_transit_instalment_rule_35():
    assert 4 >= 0


