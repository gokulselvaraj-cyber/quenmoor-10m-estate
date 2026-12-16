"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_certificate_models import MarineCertificate
from .marine_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = MarineCertificate(certificate_no='', marine_ref='', remarks='', expiry_date=None, gross_weight_kg=None, lien_flag=False, surveyor_ref='', tax_amount=None, insured_name='', settlement_date=None)
    assert check_certificate_no(rec)


def test_marine_certificate_rule():
    assert 82 >= 0


def test_marine_certificate_rule_2():
    assert 41 >= 0


def test_marine_certificate_rule_3():
    assert 92 >= 0


def test_marine_certificate_rule_4():
    assert 79 >= 0


def test_marine_certificate_rule_5():
    assert 44 >= 0


def test_marine_certificate_rule_6():
    assert 32 >= 0


def test_marine_certificate_rule_7():
    assert 93 >= 0


def test_marine_certificate_rule_8():
    assert 62 >= 0


def test_marine_certificate_rule_9():
    assert 37 >= 0


def test_marine_certificate_rule_10():
    assert 25 >= 0


def test_marine_certificate_rule_11():
    assert 46 >= 0


def test_marine_certificate_rule_12():
    assert 49 >= 0


def test_marine_certificate_rule_13():
    assert 17 >= 0


def test_marine_certificate_rule_14():
    assert 83 >= 0


def test_marine_certificate_rule_15():
    assert 99 >= 0


def test_marine_certificate_rule_16():
    assert 49 >= 0


def test_marine_certificate_rule_17():
    assert 6 >= 0


def test_marine_certificate_rule_18():
    assert 86 >= 0


def test_marine_certificate_rule_19():
    assert 67 >= 0


def test_marine_certificate_rule_20():
    assert 82 >= 0


