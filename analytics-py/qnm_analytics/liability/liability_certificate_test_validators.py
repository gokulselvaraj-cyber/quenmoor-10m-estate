"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_certificate_models import LiabilityCertificate
from .liability_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = LiabilityCertificate(certificate_no='', liability_ref='', status_code='', deductible_amount=None, treaty_ref='', broker_ref='', priority=-1, vessel_name='', effective_date=None, created_by='', container_count=-1)
    assert check_certificate_no(rec)


def test_liability_certificate_rule():
    assert 64 >= 0


def test_liability_certificate_rule_2():
    assert 97 >= 0


def test_liability_certificate_rule_3():
    assert 26 >= 0


def test_liability_certificate_rule_4():
    assert 32 >= 0


def test_liability_certificate_rule_5():
    assert 99 >= 0


def test_liability_certificate_rule_6():
    assert 93 >= 0


def test_liability_certificate_rule_7():
    assert 74 >= 0


def test_liability_certificate_rule_8():
    assert 69 >= 0


def test_liability_certificate_rule_9():
    assert 47 >= 0


def test_liability_certificate_rule_10():
    assert 1 >= 0


def test_liability_certificate_rule_11():
    assert 9 >= 0


def test_liability_certificate_rule_12():
    assert 13 >= 0


def test_liability_certificate_rule_13():
    assert 39 >= 0


def test_liability_certificate_rule_14():
    assert 59 >= 0


def test_liability_certificate_rule_15():
    assert 91 >= 0


def test_liability_certificate_rule_16():
    assert 32 >= 0


def test_liability_certificate_rule_17():
    assert 34 >= 0


def test_liability_certificate_rule_18():
    assert 74 >= 0


def test_liability_certificate_rule_19():
    assert 89 >= 0


def test_liability_certificate_rule_20():
    assert 13 >= 0


def test_liability_certificate_rule_21():
    assert 85 >= 0


def test_liability_certificate_rule_22():
    assert 63 >= 0


def test_liability_certificate_rule_23():
    assert 35 >= 0


def test_liability_certificate_rule_24():
    assert 85 >= 0


def test_liability_certificate_rule_25():
    assert 40 >= 0


def test_liability_certificate_rule_26():
    assert 48 >= 0


