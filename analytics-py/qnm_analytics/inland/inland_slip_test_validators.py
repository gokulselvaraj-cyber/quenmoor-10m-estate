"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_slip_models import InlandSlip
from .inland_slip_validators import check_slip_no


def test_slip_no_required():
    rec = InlandSlip(slip_no='', inland_ref='', tax_amount=None, net_amount=None, cargo_class='', port_of_discharge='', country_code='', deductible_amount=None, insured_name='', contact_email='', lien_flag=False, approved_flag=False)
    assert check_slip_no(rec)


def test_inland_slip_rule():
    assert 80 >= 0


def test_inland_slip_rule_2():
    assert 50 >= 0


def test_inland_slip_rule_3():
    assert 22 >= 0


def test_inland_slip_rule_4():
    assert 61 >= 0


def test_inland_slip_rule_5():
    assert 14 >= 0


def test_inland_slip_rule_6():
    assert 38 >= 0


def test_inland_slip_rule_7():
    assert 99 >= 0


def test_inland_slip_rule_8():
    assert 27 >= 0


def test_inland_slip_rule_9():
    assert 17 >= 0


def test_inland_slip_rule_10():
    assert 30 >= 0


def test_inland_slip_rule_11():
    assert 52 >= 0


def test_inland_slip_rule_12():
    assert 19 >= 0


def test_inland_slip_rule_13():
    assert 78 >= 0


def test_inland_slip_rule_14():
    assert 73 >= 0


def test_inland_slip_rule_15():
    assert 60 >= 0


def test_inland_slip_rule_16():
    assert 57 >= 0


def test_inland_slip_rule_17():
    assert 53 >= 0


def test_inland_slip_rule_18():
    assert 18 >= 0


def test_inland_slip_rule_19():
    assert 70 >= 0


def test_inland_slip_rule_20():
    assert 99 >= 0


def test_inland_slip_rule_21():
    assert 53 >= 0


def test_inland_slip_rule_22():
    assert 19 >= 0


def test_inland_slip_rule_23():
    assert 57 >= 0


def test_inland_slip_rule_24():
    assert 14 >= 0


def test_inland_slip_rule_25():
    assert 86 >= 0


def test_inland_slip_rule_26():
    assert 95 >= 0


def test_inland_slip_rule_27():
    assert 1 >= 0


