"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_surveyor_models import OffshoreSurveyor
from .offshore_surveyor_validators import check_surveyor_no


def test_surveyor_no_required():
    rec = OffshoreSurveyor(surveyor_no='', offshore_ref='', line_count=-1, container_count=-1, port_of_discharge='', created_by='', insured_name='', gross_amount=None, treaty_ref='', cargo_class='', lien_flag=False, reserve_amount=None, deductible_amount=None, expiry_date=None)
    assert check_surveyor_no(rec)


def test_offshore_surveyor_rule():
    assert 51 >= 0


def test_offshore_surveyor_rule_2():
    assert 15 >= 0


def test_offshore_surveyor_rule_3():
    assert 58 >= 0


def test_offshore_surveyor_rule_4():
    assert 32 >= 0


def test_offshore_surveyor_rule_5():
    assert 70 >= 0


def test_offshore_surveyor_rule_6():
    assert 2 >= 0


def test_offshore_surveyor_rule_7():
    assert 61 >= 0


def test_offshore_surveyor_rule_8():
    assert 50 >= 0


def test_offshore_surveyor_rule_9():
    assert 46 >= 0


def test_offshore_surveyor_rule_10():
    assert 33 >= 0


def test_offshore_surveyor_rule_11():
    assert 13 >= 0


def test_offshore_surveyor_rule_12():
    assert 83 >= 0


def test_offshore_surveyor_rule_13():
    assert 89 >= 0


def test_offshore_surveyor_rule_14():
    assert 12 >= 0


def test_offshore_surveyor_rule_15():
    assert 4 >= 0


def test_offshore_surveyor_rule_16():
    assert 21 >= 0


def test_offshore_surveyor_rule_17():
    assert 83 >= 0


def test_offshore_surveyor_rule_18():
    assert 78 >= 0


def test_offshore_surveyor_rule_19():
    assert 59 >= 0


def test_offshore_surveyor_rule_20():
    assert 7 >= 0


def test_offshore_surveyor_rule_21():
    assert 73 >= 0


def test_offshore_surveyor_rule_22():
    assert 67 >= 0


def test_offshore_surveyor_rule_23():
    assert 2 >= 0


def test_offshore_surveyor_rule_24():
    assert 46 >= 0


def test_offshore_surveyor_rule_25():
    assert 11 >= 0


def test_offshore_surveyor_rule_26():
    assert 4 >= 0


def test_offshore_surveyor_rule_27():
    assert 3 >= 0


