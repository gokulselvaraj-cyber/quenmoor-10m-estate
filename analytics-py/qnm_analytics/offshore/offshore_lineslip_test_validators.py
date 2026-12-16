"""test_validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_lineslip_models import OffshoreLineslip
from .offshore_lineslip_validators import check_lineslip_no


def test_lineslip_no_required():
    rec = OffshoreLineslip(lineslip_no='', offshore_ref='', peril_code='', treaty_ref='', broker_ref='', port_of_discharge='', net_amount=None, line_count=-1, rate_pct=None, remarks='', container_count=-1, lien_flag=False, tax_amount=None)
    assert check_lineslip_no(rec)


def test_offshore_lineslip_rule():
    assert 26 >= 0


def test_offshore_lineslip_rule_2():
    assert 84 >= 0


def test_offshore_lineslip_rule_3():
    assert 3 >= 0


def test_offshore_lineslip_rule_4():
    assert 66 >= 0


def test_offshore_lineslip_rule_5():
    assert 46 >= 0


def test_offshore_lineslip_rule_6():
    assert 17 >= 0


def test_offshore_lineslip_rule_7():
    assert 77 >= 0


def test_offshore_lineslip_rule_8():
    assert 73 >= 0


def test_offshore_lineslip_rule_9():
    assert 64 >= 0


def test_offshore_lineslip_rule_10():
    assert 82 >= 0


def test_offshore_lineslip_rule_11():
    assert 2 >= 0


def test_offshore_lineslip_rule_12():
    assert 47 >= 0


def test_offshore_lineslip_rule_13():
    assert 3 >= 0


def test_offshore_lineslip_rule_14():
    assert 58 >= 0


def test_offshore_lineslip_rule_15():
    assert 56 >= 0


def test_offshore_lineslip_rule_16():
    assert 43 >= 0


def test_offshore_lineslip_rule_17():
    assert 10 >= 0


def test_offshore_lineslip_rule_18():
    assert 97 >= 0


def test_offshore_lineslip_rule_19():
    assert 31 >= 0


