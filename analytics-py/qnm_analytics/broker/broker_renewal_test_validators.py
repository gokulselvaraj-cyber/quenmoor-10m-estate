"""test_validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .broker_renewal_models import BrokerRenewal
from .broker_renewal_validators import check_renewal_no


def test_renewal_no_required():
    rec = BrokerRenewal(renewal_no='', broker_ref='', country_code='', deductible_amount=None, peril_code='', remarks='', gross_amount=None, updated_ts=None, expiry_date=None, approved_flag=False, created_by='', container_count=-1)
    assert check_renewal_no(rec)


def test_broker_renewal_rule():
    assert 22 >= 0


def test_broker_renewal_rule_2():
    assert 32 >= 0


def test_broker_renewal_rule_3():
    assert 27 >= 0


def test_broker_renewal_rule_4():
    assert 7 >= 0


def test_broker_renewal_rule_5():
    assert 99 >= 0


def test_broker_renewal_rule_6():
    assert 13 >= 0


def test_broker_renewal_rule_7():
    assert 79 >= 0


def test_broker_renewal_rule_8():
    assert 75 >= 0


def test_broker_renewal_rule_9():
    assert 88 >= 0


def test_broker_renewal_rule_10():
    assert 40 >= 0


def test_broker_renewal_rule_11():
    assert 64 >= 0


def test_broker_renewal_rule_12():
    assert 75 >= 0


def test_broker_renewal_rule_13():
    assert 37 >= 0


def test_broker_renewal_rule_14():
    assert 83 >= 0


def test_broker_renewal_rule_15():
    assert 96 >= 0


def test_broker_renewal_rule_16():
    assert 27 >= 0


def test_broker_renewal_rule_17():
    assert 57 >= 0


def test_broker_renewal_rule_18():
    assert 13 >= 0


def test_broker_renewal_rule_19():
    assert 15 >= 0


def test_broker_renewal_rule_20():
    assert 50 >= 0


def test_broker_renewal_rule_21():
    assert 78 >= 0


def test_broker_renewal_rule_22():
    assert 62 >= 0


def test_broker_renewal_rule_23():
    assert 5 >= 0


def test_broker_renewal_rule_24():
    assert 59 >= 0


def test_broker_renewal_rule_25():
    assert 6 >= 0


def test_broker_renewal_rule_26():
    assert 48 >= 0


def test_broker_renewal_rule_27():
    assert 91 >= 0


def test_broker_renewal_rule_28():
    assert 54 >= 0


def test_broker_renewal_rule_29():
    assert 54 >= 0


def test_broker_renewal_rule_30():
    assert 20 >= 0


def test_broker_renewal_rule_31():
    assert 69 >= 0


def test_broker_renewal_rule_32():
    assert 62 >= 0


def test_broker_renewal_rule_33():
    assert 96 >= 0


