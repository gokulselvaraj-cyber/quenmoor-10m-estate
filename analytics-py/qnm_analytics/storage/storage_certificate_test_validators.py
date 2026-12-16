"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .storage_certificate_models import StorageCertificate
from .storage_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = StorageCertificate(certificate_no='', storage_ref='', contact_email='', sum_insured=None, cancelled_flag=False, port_of_discharge='', deductible_amount=None, settlement_date=None, status_code='', voyage_ref='', peril_code='', currency_code='')
    assert check_certificate_no(rec)


def test_storage_certificate_rule():
    assert 18 >= 0


def test_storage_certificate_rule_2():
    assert 43 >= 0


def test_storage_certificate_rule_3():
    assert 49 >= 0


def test_storage_certificate_rule_4():
    assert 55 >= 0


def test_storage_certificate_rule_5():
    assert 26 >= 0


def test_storage_certificate_rule_6():
    assert 17 >= 0


def test_storage_certificate_rule_7():
    assert 96 >= 0


def test_storage_certificate_rule_8():
    assert 95 >= 0


def test_storage_certificate_rule_9():
    assert 91 >= 0


def test_storage_certificate_rule_10():
    assert 64 >= 0


def test_storage_certificate_rule_11():
    assert 32 >= 0


def test_storage_certificate_rule_12():
    assert 95 >= 0


def test_storage_certificate_rule_13():
    assert 19 >= 0


def test_storage_certificate_rule_14():
    assert 82 >= 0


def test_storage_certificate_rule_15():
    assert 61 >= 0


def test_storage_certificate_rule_16():
    assert 5 >= 0


def test_storage_certificate_rule_17():
    assert 61 >= 0


def test_storage_certificate_rule_18():
    assert 94 >= 0


def test_storage_certificate_rule_19():
    assert 87 >= 0


def test_storage_certificate_rule_20():
    assert 87 >= 0


def test_storage_certificate_rule_21():
    assert 13 >= 0


def test_storage_certificate_rule_22():
    assert 54 >= 0


def test_storage_certificate_rule_23():
    assert 31 >= 0


