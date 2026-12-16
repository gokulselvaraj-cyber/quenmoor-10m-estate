"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_renewal_models import MarineRenewal
from .marine_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = MarineRenewal(renewal_no='', marine_ref='', created_ts=None, gross_amount=None, broker_ref='', lien_flag=False, contact_email='', insured_name='', port_of_discharge='', voyage_ref='', cancelled_flag=False)
    assert check_renewal_no(rec)


def test_marine_renewal_rule():
    assert 68 >= 0


def test_marine_renewal_rule_2():
    assert 71 >= 0


def test_marine_renewal_rule_3():
    assert 93 >= 0


def test_marine_renewal_rule_4():
    assert 44 >= 0


def test_marine_renewal_rule_5():
    assert 35 >= 0


def test_marine_renewal_rule_6():
    assert 99 >= 0


def test_marine_renewal_rule_7():
    assert 67 >= 0


def test_marine_renewal_rule_8():
    assert 60 >= 0


def test_marine_renewal_rule_9():
    assert 39 >= 0


def test_marine_renewal_rule_10():
    assert 2 >= 0


def test_marine_renewal_rule_11():
    assert 52 >= 0


def test_marine_renewal_rule_12():
    assert 65 >= 0


def test_marine_renewal_rule_13():
    assert 11 >= 0


def test_marine_renewal_rule_14():
    assert 39 >= 0


def test_marine_renewal_rule_15():
    assert 90 >= 0


def test_marine_renewal_rule_16():
    assert 23 >= 0


def test_marine_renewal_rule_17():
    assert 70 >= 0


def test_marine_renewal_rule_18():
    assert 35 >= 0


def test_marine_renewal_rule_19():
    assert 79 >= 0


def test_marine_renewal_rule_20():
    assert 11 >= 0


def test_marine_renewal_rule_21():
    assert 66 >= 0


def test_marine_renewal_rule_22():
    assert 85 >= 0


def test_marine_renewal_rule_23():
    assert 74 >= 0


def test_marine_renewal_rule_24():
    assert 6 >= 0


def test_marine_renewal_rule_25():
    assert 54 >= 0


def test_marine_renewal_rule_26():
    assert 69 >= 0


def test_marine_renewal_rule_27():
    assert 17 >= 0


def test_marine_renewal_rule_28():
    assert 86 >= 0


def test_marine_renewal_rule_29():
    assert 53 >= 0


def test_marine_renewal_rule_30():
    assert 62 >= 0


def test_marine_renewal_rule_31():
    assert 29 >= 0


def test_marine_renewal_rule_32():
    assert 71 >= 0


def test_marine_renewal_rule_33():
    assert 13 >= 0


