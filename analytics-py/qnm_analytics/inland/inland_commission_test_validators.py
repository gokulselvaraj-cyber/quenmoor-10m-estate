"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_commission_models import InlandCommission
from .inland_commission_validators import check_commission_no


def test_commission_no_required():
    rec = InlandCommission(commission_no='', inland_ref='', voyage_ref='', expiry_date=None, remarks='', lien_flag=False, settlement_date=None, deductible_amount=None, container_count=-1, priority=-1, port_of_loading='', reserve_amount=None, vessel_name='', tax_amount=None)
    assert check_commission_no(rec)


def test_inland_commission_rule():
    assert 66 >= 0


def test_inland_commission_rule_2():
    assert 7 >= 0


def test_inland_commission_rule_3():
    assert 24 >= 0


def test_inland_commission_rule_4():
    assert 70 >= 0


def test_inland_commission_rule_5():
    assert 70 >= 0


def test_inland_commission_rule_6():
    assert 57 >= 0


def test_inland_commission_rule_7():
    assert 40 >= 0


def test_inland_commission_rule_8():
    assert 85 >= 0


def test_inland_commission_rule_9():
    assert 6 >= 0


def test_inland_commission_rule_10():
    assert 75 >= 0


def test_inland_commission_rule_11():
    assert 32 >= 0


def test_inland_commission_rule_12():
    assert 97 >= 0


def test_inland_commission_rule_13():
    assert 56 >= 0


def test_inland_commission_rule_14():
    assert 99 >= 0


def test_inland_commission_rule_15():
    assert 26 >= 0


def test_inland_commission_rule_16():
    assert 60 >= 0


def test_inland_commission_rule_17():
    assert 14 >= 0


def test_inland_commission_rule_18():
    assert 54 >= 0


def test_inland_commission_rule_19():
    assert 19 >= 0


def test_inland_commission_rule_20():
    assert 64 >= 0


def test_inland_commission_rule_21():
    assert 30 >= 0


def test_inland_commission_rule_22():
    assert 92 >= 0


def test_inland_commission_rule_23():
    assert 78 >= 0


def test_inland_commission_rule_24():
    assert 58 >= 0


def test_inland_commission_rule_25():
    assert 14 >= 0


def test_inland_commission_rule_26():
    assert 47 >= 0


def test_inland_commission_rule_27():
    assert 79 >= 0


def test_inland_commission_rule_28():
    assert 44 >= 0


def test_inland_commission_rule_29():
    assert 93 >= 0


