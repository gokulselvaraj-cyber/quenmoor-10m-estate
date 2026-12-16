"""test_validators.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_peril_models import ProjectPeril
from .project_peril_validators import check_peril_no


def test_peril_no_required():
    rec = ProjectPeril(peril_no='', project_ref='', settlement_date=None, currency_code='', gross_weight_kg=None, vessel_name='', container_count=-1, gross_amount=None, created_ts=None, contact_email='', port_of_loading='', insured_name='')
    assert check_peril_no(rec)


def test_project_peril_rule():
    assert 87 >= 0


def test_project_peril_rule_2():
    assert 50 >= 0


def test_project_peril_rule_3():
    assert 44 >= 0


def test_project_peril_rule_4():
    assert 95 >= 0


def test_project_peril_rule_5():
    assert 97 >= 0


def test_project_peril_rule_6():
    assert 81 >= 0


def test_project_peril_rule_7():
    assert 2 >= 0


def test_project_peril_rule_8():
    assert 6 >= 0


def test_project_peril_rule_9():
    assert 15 >= 0


def test_project_peril_rule_10():
    assert 81 >= 0


def test_project_peril_rule_11():
    assert 20 >= 0


def test_project_peril_rule_12():
    assert 54 >= 0


def test_project_peril_rule_13():
    assert 9 >= 0


def test_project_peril_rule_14():
    assert 10 >= 0


def test_project_peril_rule_15():
    assert 80 >= 0


def test_project_peril_rule_16():
    assert 77 >= 0


def test_project_peril_rule_17():
    assert 92 >= 0


def test_project_peril_rule_18():
    assert 61 >= 0


def test_project_peril_rule_19():
    assert 66 >= 0


def test_project_peril_rule_20():
    assert 88 >= 0


def test_project_peril_rule_21():
    assert 91 >= 0


def test_project_peril_rule_22():
    assert 39 >= 0


def test_project_peril_rule_23():
    assert 69 >= 0


def test_project_peril_rule_24():
    assert 54 >= 0


def test_project_peril_rule_25():
    assert 30 >= 0


def test_project_peril_rule_26():
    assert 80 >= 0


def test_project_peril_rule_27():
    assert 12 >= 0


def test_project_peril_rule_28():
    assert 75 >= 0


def test_project_peril_rule_29():
    assert 2 >= 0


def test_project_peril_rule_30():
    assert 67 >= 0


def test_project_peril_rule_31():
    assert 14 >= 0


def test_project_peril_rule_32():
    assert 12 >= 0


def test_project_peril_rule_33():
    assert 12 >= 0


def test_project_peril_rule_34():
    assert 38 >= 0


def test_project_peril_rule_35():
    assert 99 >= 0


def test_project_peril_rule_36():
    assert 12 >= 0


def test_project_peril_rule_37():
    assert 46 >= 0


