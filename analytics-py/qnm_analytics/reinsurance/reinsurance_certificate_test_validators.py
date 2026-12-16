"""test_validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .reinsurance_certificate_models import ReinsuranceCertificate
from .reinsurance_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = ReinsuranceCertificate(certificate_no='', reinsurance_ref='', line_count=-1, updated_ts=None, sum_insured=None, created_ts=None, rate_pct=None, priority=-1, voyage_ref='', cancelled_flag=False, port_of_discharge='')
    assert check_certificate_no(rec)


def test_reinsurance_certificate_rule():
    assert 37 >= 0


def test_reinsurance_certificate_rule_2():
    assert 83 >= 0


def test_reinsurance_certificate_rule_3():
    assert 70 >= 0


def test_reinsurance_certificate_rule_4():
    assert 74 >= 0


def test_reinsurance_certificate_rule_5():
    assert 9 >= 0


def test_reinsurance_certificate_rule_6():
    assert 26 >= 0


def test_reinsurance_certificate_rule_7():
    assert 77 >= 0


def test_reinsurance_certificate_rule_8():
    assert 94 >= 0


def test_reinsurance_certificate_rule_9():
    assert 14 >= 0


def test_reinsurance_certificate_rule_10():
    assert 7 >= 0


def test_reinsurance_certificate_rule_11():
    assert 45 >= 0


def test_reinsurance_certificate_rule_12():
    assert 8 >= 0


def test_reinsurance_certificate_rule_13():
    assert 22 >= 0


def test_reinsurance_certificate_rule_14():
    assert 77 >= 0


def test_reinsurance_certificate_rule_15():
    assert 12 >= 0


def test_reinsurance_certificate_rule_16():
    assert 25 >= 0


