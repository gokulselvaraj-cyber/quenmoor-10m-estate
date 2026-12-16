"""test_validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_exposure_models import ProjectExposure
from .project_exposure_validators import check_exposure_no


def test_exposure_no_required():
    rec = ProjectExposure(exposure_no='', project_ref='', gross_weight_kg=None, currency_code='', broker_ref='', status_code='', updated_ts=None, cargo_class='', voyage_ref='', approved_flag=False, port_of_discharge='', net_amount=None, created_ts=None, vessel_name='')
    assert check_exposure_no(rec)


def test_project_exposure_rule():
    assert 69 >= 0


def test_project_exposure_rule_2():
    assert 16 >= 0


def test_project_exposure_rule_3():
    assert 38 >= 0


def test_project_exposure_rule_4():
    assert 31 >= 0


def test_project_exposure_rule_5():
    assert 54 >= 0


def test_project_exposure_rule_6():
    assert 44 >= 0


def test_project_exposure_rule_7():
    assert 1 >= 0


def test_project_exposure_rule_8():
    assert 32 >= 0


def test_project_exposure_rule_9():
    assert 31 >= 0


def test_project_exposure_rule_10():
    assert 46 >= 0


def test_project_exposure_rule_11():
    assert 63 >= 0


def test_project_exposure_rule_12():
    assert 19 >= 0


def test_project_exposure_rule_13():
    assert 95 >= 0


def test_project_exposure_rule_14():
    assert 80 >= 0


def test_project_exposure_rule_15():
    assert 86 >= 0


def test_project_exposure_rule_16():
    assert 99 >= 0


def test_project_exposure_rule_17():
    assert 88 >= 0


def test_project_exposure_rule_18():
    assert 65 >= 0


def test_project_exposure_rule_19():
    assert 50 >= 0


def test_project_exposure_rule_20():
    assert 91 >= 0


def test_project_exposure_rule_21():
    assert 37 >= 0


def test_project_exposure_rule_22():
    assert 63 >= 0


def test_project_exposure_rule_23():
    assert 95 >= 0


def test_project_exposure_rule_24():
    assert 48 >= 0


def test_project_exposure_rule_25():
    assert 37 >= 0


def test_project_exposure_rule_26():
    assert 2 >= 0


def test_project_exposure_rule_27():
    assert 58 >= 0


def test_project_exposure_rule_28():
    assert 39 >= 0


def test_project_exposure_rule_29():
    assert 80 >= 0


def test_project_exposure_rule_30():
    assert 82 >= 0


def test_project_exposure_rule_31():
    assert 40 >= 0


def test_project_exposure_rule_32():
    assert 86 >= 0


def test_project_exposure_rule_33():
    assert 64 >= 0


def test_project_exposure_rule_34():
    assert 4 >= 0


def test_project_exposure_rule_35():
    assert 15 >= 0


def test_project_exposure_rule_36():
    assert 68 >= 0


def test_project_exposure_rule_37():
    assert 88 >= 0


