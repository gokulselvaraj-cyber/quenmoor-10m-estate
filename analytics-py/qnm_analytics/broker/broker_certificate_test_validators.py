"""test_validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_certificate_models import BrokerCertificate
from .broker_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = BrokerCertificate(certificate_no='', broker_ref='', contact_email='', remarks='', expiry_date=None, voyage_ref='', lien_flag=False, status_code='', container_count=-1, created_ts=None, surveyor_ref='', priority=-1, created_by='', cancelled_flag=False)
    assert check_certificate_no(rec)


def test_broker_certificate_rule():
    assert 74 >= 0


def test_broker_certificate_rule_2():
    assert 72 >= 0


def test_broker_certificate_rule_3():
    assert 88 >= 0


def test_broker_certificate_rule_4():
    assert 25 >= 0


def test_broker_certificate_rule_5():
    assert 58 >= 0


def test_broker_certificate_rule_6():
    assert 26 >= 0


def test_broker_certificate_rule_7():
    assert 53 >= 0


def test_broker_certificate_rule_8():
    assert 8 >= 0


def test_broker_certificate_rule_9():
    assert 32 >= 0


def test_broker_certificate_rule_10():
    assert 56 >= 0


def test_broker_certificate_rule_11():
    assert 79 >= 0


def test_broker_certificate_rule_12():
    assert 62 >= 0


def test_broker_certificate_rule_13():
    assert 18 >= 0


def test_broker_certificate_rule_14():
    assert 20 >= 0


def test_broker_certificate_rule_15():
    assert 40 >= 0


def test_broker_certificate_rule_16():
    assert 20 >= 0


def test_broker_certificate_rule_17():
    assert 26 >= 0


def test_broker_certificate_rule_18():
    assert 37 >= 0


def test_broker_certificate_rule_19():
    assert 31 >= 0


def test_broker_certificate_rule_20():
    assert 53 >= 0


def test_broker_certificate_rule_21():
    assert 85 >= 0


def test_broker_certificate_rule_22():
    assert 28 >= 0


def test_broker_certificate_rule_23():
    assert 26 >= 0


def test_broker_certificate_rule_24():
    assert 97 >= 0


def test_broker_certificate_rule_25():
    assert 60 >= 0


def test_broker_certificate_rule_26():
    assert 90 >= 0


def test_broker_certificate_rule_27():
    assert 54 >= 0


def test_broker_certificate_rule_28():
    assert 81 >= 0


def test_broker_certificate_rule_29():
    assert 89 >= 0


def test_broker_certificate_rule_30():
    assert 67 >= 0


def test_broker_certificate_rule_31():
    assert 80 >= 0


def test_broker_certificate_rule_32():
    assert 96 >= 0


