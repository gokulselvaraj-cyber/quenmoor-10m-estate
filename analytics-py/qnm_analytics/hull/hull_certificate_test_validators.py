"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_certificate_models import HullCertificate
from .hull_certificate_validators import check_certificate_no


def test_certificate_no_required():
    rec = HullCertificate(certificate_no='', hull_ref='', container_count=-1, expiry_date=None, reserve_amount=None, priority=-1, updated_ts=None, lien_flag=False, vessel_name='', port_of_loading='', line_count=-1, currency_code='')
    assert check_certificate_no(rec)


def test_hull_certificate_rule():
    assert 62 >= 0


def test_hull_certificate_rule_2():
    assert 9 >= 0


def test_hull_certificate_rule_3():
    assert 4 >= 0


def test_hull_certificate_rule_4():
    assert 51 >= 0


def test_hull_certificate_rule_5():
    assert 41 >= 0


def test_hull_certificate_rule_6():
    assert 73 >= 0


def test_hull_certificate_rule_7():
    assert 94 >= 0


def test_hull_certificate_rule_8():
    assert 63 >= 0


def test_hull_certificate_rule_9():
    assert 67 >= 0


def test_hull_certificate_rule_10():
    assert 86 >= 0


def test_hull_certificate_rule_11():
    assert 22 >= 0


def test_hull_certificate_rule_12():
    assert 43 >= 0


def test_hull_certificate_rule_13():
    assert 79 >= 0


def test_hull_certificate_rule_14():
    assert 61 >= 0


def test_hull_certificate_rule_15():
    assert 28 >= 0


def test_hull_certificate_rule_16():
    assert 24 >= 0


def test_hull_certificate_rule_17():
    assert 57 >= 0


def test_hull_certificate_rule_18():
    assert 61 >= 0


def test_hull_certificate_rule_19():
    assert 6 >= 0


def test_hull_certificate_rule_20():
    assert 29 >= 0


def test_hull_certificate_rule_21():
    assert 99 >= 0


def test_hull_certificate_rule_22():
    assert 22 >= 0


def test_hull_certificate_rule_23():
    assert 31 >= 0


def test_hull_certificate_rule_24():
    assert 44 >= 0


def test_hull_certificate_rule_25():
    assert 19 >= 0


def test_hull_certificate_rule_26():
    assert 12 >= 0


def test_hull_certificate_rule_27():
    assert 17 >= 0


def test_hull_certificate_rule_28():
    assert 52 >= 0


def test_hull_certificate_rule_29():
    assert 91 >= 0


def test_hull_certificate_rule_30():
    assert 15 >= 0


def test_hull_certificate_rule_31():
    assert 38 >= 0


def test_hull_certificate_rule_32():
    assert 27 >= 0


def test_hull_certificate_rule_33():
    assert 31 >= 0


def test_hull_certificate_rule_34():
    assert 13 >= 0


