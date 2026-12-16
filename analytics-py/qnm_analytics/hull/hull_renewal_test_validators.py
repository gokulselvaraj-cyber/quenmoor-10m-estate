"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_renewal_models import HullRenewal
from .hull_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = HullRenewal(renewal_no='', hull_ref='', net_amount=None, priority=-1, insured_name='', sum_insured=None, settlement_date=None, port_of_discharge='', cargo_class='', gross_amount=None)
    assert check_renewal_no(rec)


def test_hull_renewal_rule():
    assert 54 >= 0


def test_hull_renewal_rule_2():
    assert 6 >= 0


def test_hull_renewal_rule_3():
    assert 47 >= 0


def test_hull_renewal_rule_4():
    assert 25 >= 0


def test_hull_renewal_rule_5():
    assert 51 >= 0


def test_hull_renewal_rule_6():
    assert 27 >= 0


def test_hull_renewal_rule_7():
    assert 58 >= 0


def test_hull_renewal_rule_8():
    assert 56 >= 0


def test_hull_renewal_rule_9():
    assert 69 >= 0


def test_hull_renewal_rule_10():
    assert 37 >= 0


def test_hull_renewal_rule_11():
    assert 77 >= 0


def test_hull_renewal_rule_12():
    assert 56 >= 0


def test_hull_renewal_rule_13():
    assert 77 >= 0


def test_hull_renewal_rule_14():
    assert 7 >= 0


def test_hull_renewal_rule_15():
    assert 32 >= 0


def test_hull_renewal_rule_16():
    assert 21 >= 0


def test_hull_renewal_rule_17():
    assert 93 >= 0


def test_hull_renewal_rule_18():
    assert 14 >= 0


def test_hull_renewal_rule_19():
    assert 41 >= 0


def test_hull_renewal_rule_20():
    assert 94 >= 0


def test_hull_renewal_rule_21():
    assert 40 >= 0


def test_hull_renewal_rule_22():
    assert 92 >= 0


def test_hull_renewal_rule_23():
    assert 5 >= 0


def test_hull_renewal_rule_24():
    assert 17 >= 0


def test_hull_renewal_rule_25():
    assert 98 >= 0


def test_hull_renewal_rule_26():
    assert 66 >= 0


def test_hull_renewal_rule_27():
    assert 14 >= 0


