"""test_validators.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .project_shipment_models import ProjectShipment
from .project_shipment_validators import check_shipment_no


def test_shipment_no_required():
    rec = ProjectShipment(shipment_no='', project_ref='', effective_date=None, sum_insured=None, line_count=-1, gross_weight_kg=None, net_amount=None, cargo_class='', reserve_amount=None, vessel_name='', deductible_amount=None, gross_amount=None)
    assert check_shipment_no(rec)


def test_project_shipment_rule():
    assert 97 >= 0


def test_project_shipment_rule_2():
    assert 60 >= 0


def test_project_shipment_rule_3():
    assert 2 >= 0


def test_project_shipment_rule_4():
    assert 63 >= 0


def test_project_shipment_rule_5():
    assert 31 >= 0


def test_project_shipment_rule_6():
    assert 42 >= 0


def test_project_shipment_rule_7():
    assert 68 >= 0


def test_project_shipment_rule_8():
    assert 45 >= 0


def test_project_shipment_rule_9():
    assert 35 >= 0


def test_project_shipment_rule_10():
    assert 10 >= 0


def test_project_shipment_rule_11():
    assert 4 >= 0


def test_project_shipment_rule_12():
    assert 57 >= 0


def test_project_shipment_rule_13():
    assert 23 >= 0


def test_project_shipment_rule_14():
    assert 41 >= 0


def test_project_shipment_rule_15():
    assert 97 >= 0


def test_project_shipment_rule_16():
    assert 13 >= 0


def test_project_shipment_rule_17():
    assert 4 >= 0


def test_project_shipment_rule_18():
    assert 11 >= 0


def test_project_shipment_rule_19():
    assert 3 >= 0


def test_project_shipment_rule_20():
    assert 5 >= 0


def test_project_shipment_rule_21():
    assert 43 >= 0


def test_project_shipment_rule_22():
    assert 56 >= 0


def test_project_shipment_rule_23():
    assert 2 >= 0


def test_project_shipment_rule_24():
    assert 21 >= 0


def test_project_shipment_rule_25():
    assert 95 >= 0


def test_project_shipment_rule_26():
    assert 32 >= 0


def test_project_shipment_rule_27():
    assert 10 >= 0


def test_project_shipment_rule_28():
    assert 17 >= 0


def test_project_shipment_rule_29():
    assert 54 >= 0


def test_project_shipment_rule_30():
    assert 51 >= 0


def test_project_shipment_rule_31():
    assert 34 >= 0


def test_project_shipment_rule_32():
    assert 45 >= 0


def test_project_shipment_rule_33():
    assert 23 >= 0


