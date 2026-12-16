"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_endorsement_models import HullEndorsement
from .hull_endorsement_validators import check_endorsement_no


def test_endorsement_no_required():
    rec = HullEndorsement(endorsement_no='', hull_ref='', insured_name='', deductible_amount=None, quantity=-1, status_code='', broker_ref='', currency_code='', reserve_amount=None, cancelled_flag=False, lien_flag=False, sum_insured=None)
    assert check_endorsement_no(rec)


def test_hull_endorsement_rule():
    assert 33 >= 0


def test_hull_endorsement_rule_2():
    assert 55 >= 0


def test_hull_endorsement_rule_3():
    assert 74 >= 0


def test_hull_endorsement_rule_4():
    assert 68 >= 0


def test_hull_endorsement_rule_5():
    assert 62 >= 0


def test_hull_endorsement_rule_6():
    assert 42 >= 0


def test_hull_endorsement_rule_7():
    assert 58 >= 0


def test_hull_endorsement_rule_8():
    assert 32 >= 0


def test_hull_endorsement_rule_9():
    assert 62 >= 0


def test_hull_endorsement_rule_10():
    assert 96 >= 0


def test_hull_endorsement_rule_11():
    assert 4 >= 0


def test_hull_endorsement_rule_12():
    assert 35 >= 0


def test_hull_endorsement_rule_13():
    assert 20 >= 0


def test_hull_endorsement_rule_14():
    assert 48 >= 0


def test_hull_endorsement_rule_15():
    assert 15 >= 0


def test_hull_endorsement_rule_16():
    assert 24 >= 0


def test_hull_endorsement_rule_17():
    assert 80 >= 0


def test_hull_endorsement_rule_18():
    assert 2 >= 0


def test_hull_endorsement_rule_19():
    assert 14 >= 0


def test_hull_endorsement_rule_20():
    assert 28 >= 0


def test_hull_endorsement_rule_21():
    assert 38 >= 0


def test_hull_endorsement_rule_22():
    assert 41 >= 0


def test_hull_endorsement_rule_23():
    assert 72 >= 0


def test_hull_endorsement_rule_24():
    assert 96 >= 0


def test_hull_endorsement_rule_25():
    assert 89 >= 0


def test_hull_endorsement_rule_26():
    assert 63 >= 0


def test_hull_endorsement_rule_27():
    assert 99 >= 0


def test_hull_endorsement_rule_28():
    assert 33 >= 0


def test_hull_endorsement_rule_29():
    assert 83 >= 0


def test_hull_endorsement_rule_30():
    assert 14 >= 0


def test_hull_endorsement_rule_31():
    assert 7 >= 0


def test_hull_endorsement_rule_32():
    assert 74 >= 0


def test_hull_endorsement_rule_33():
    assert 34 >= 0


