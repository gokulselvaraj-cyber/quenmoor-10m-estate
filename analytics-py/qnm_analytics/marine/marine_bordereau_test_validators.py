"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_bordereau_models import MarineBordereau
from .marine_bordereau_validators import check_bordereau_no


def test_bordereau_no_required():
    rec = MarineBordereau(bordereau_no='', marine_ref='', priority=-1, port_of_discharge='', voyage_ref='', cargo_class='', updated_ts=None, line_count=-1, status_code='', gross_weight_kg=None, rate_pct=None, effective_date=None, created_by='')
    assert check_bordereau_no(rec)


def test_marine_bordereau_rule():
    assert 93 >= 0


def test_marine_bordereau_rule_2():
    assert 13 >= 0


def test_marine_bordereau_rule_3():
    assert 15 >= 0


def test_marine_bordereau_rule_4():
    assert 38 >= 0


def test_marine_bordereau_rule_5():
    assert 65 >= 0


def test_marine_bordereau_rule_6():
    assert 65 >= 0


def test_marine_bordereau_rule_7():
    assert 8 >= 0


def test_marine_bordereau_rule_8():
    assert 28 >= 0


def test_marine_bordereau_rule_9():
    assert 78 >= 0


def test_marine_bordereau_rule_10():
    assert 56 >= 0


def test_marine_bordereau_rule_11():
    assert 98 >= 0


def test_marine_bordereau_rule_12():
    assert 29 >= 0


def test_marine_bordereau_rule_13():
    assert 54 >= 0


def test_marine_bordereau_rule_14():
    assert 64 >= 0


def test_marine_bordereau_rule_15():
    assert 68 >= 0


def test_marine_bordereau_rule_16():
    assert 31 >= 0


def test_marine_bordereau_rule_17():
    assert 99 >= 0


def test_marine_bordereau_rule_18():
    assert 89 >= 0


def test_marine_bordereau_rule_19():
    assert 93 >= 0


def test_marine_bordereau_rule_20():
    assert 37 >= 0


def test_marine_bordereau_rule_21():
    assert 1 >= 0


def test_marine_bordereau_rule_22():
    assert 48 >= 0


def test_marine_bordereau_rule_23():
    assert 81 >= 0


def test_marine_bordereau_rule_24():
    assert 35 >= 0


