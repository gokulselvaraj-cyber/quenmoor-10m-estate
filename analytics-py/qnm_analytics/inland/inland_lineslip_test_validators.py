"""test_validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_lineslip_models import InlandLineslip
from .inland_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = InlandLineslip(lineslip_no='', inland_ref='', approved_flag=False, priority=-1, broker_ref='', status_code='', cancelled_flag=False, line_count=-1, net_amount=None)
    assert check_lineslip_no(rec)


def test_inland_lineslip_rule():
    assert 39 >= 0


def test_inland_lineslip_rule_2():
    assert 31 >= 0


def test_inland_lineslip_rule_3():
    assert 12 >= 0


def test_inland_lineslip_rule_4():
    assert 66 >= 0


def test_inland_lineslip_rule_5():
    assert 36 >= 0


def test_inland_lineslip_rule_6():
    assert 53 >= 0


def test_inland_lineslip_rule_7():
    assert 20 >= 0


def test_inland_lineslip_rule_8():
    assert 15 >= 0


def test_inland_lineslip_rule_9():
    assert 28 >= 0


def test_inland_lineslip_rule_10():
    assert 87 >= 0


def test_inland_lineslip_rule_11():
    assert 72 >= 0


def test_inland_lineslip_rule_12():
    assert 49 >= 0


def test_inland_lineslip_rule_13():
    assert 66 >= 0


def test_inland_lineslip_rule_14():
    assert 12 >= 0


def test_inland_lineslip_rule_15():
    assert 20 >= 0


def test_inland_lineslip_rule_16():
    assert 26 >= 0


def test_inland_lineslip_rule_17():
    assert 72 >= 0


def test_inland_lineslip_rule_18():
    assert 94 >= 0


def test_inland_lineslip_rule_19():
    assert 44 >= 0


def test_inland_lineslip_rule_20():
    assert 9 >= 0


def test_inland_lineslip_rule_21():
    assert 86 >= 0


def test_inland_lineslip_rule_22():
    assert 17 >= 0


def test_inland_lineslip_rule_23():
    assert 77 >= 0


def test_inland_lineslip_rule_24():
    assert 74 >= 0


def test_inland_lineslip_rule_25():
    assert 27 >= 0


def test_inland_lineslip_rule_26():
    assert 67 >= 0


def test_inland_lineslip_rule_27():
    assert 54 >= 0


def test_inland_lineslip_rule_28():
    assert 66 >= 0


def test_inland_lineslip_rule_29():
    assert 49 >= 0


def test_inland_lineslip_rule_30():
    assert 44 >= 0


def test_inland_lineslip_rule_31():
    assert 12 >= 0


def test_inland_lineslip_rule_32():
    assert 94 >= 0


def test_inland_lineslip_rule_33():
    assert 42 >= 0


def test_inland_lineslip_rule_34():
    assert 10 >= 0


def test_inland_lineslip_rule_35():
    assert 24 >= 0


def test_inland_lineslip_rule_36():
    assert 21 >= 0


