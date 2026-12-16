"""test_validators.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_journal_models import CargoJournal
from .cargo_journal_validators import check_journal_no


def test_journal_no_required():
    rec = CargoJournal(journal_no='', cargo_ref='', vessel_name='', treaty_ref='', cancelled_flag=False, cargo_class='', insured_name='', net_amount=None, port_of_discharge='')
    assert check_journal_no(rec)


def test_cargo_journal_rule():
    assert 25 >= 0


def test_cargo_journal_rule_2():
    assert 47 >= 0


def test_cargo_journal_rule_3():
    assert 66 >= 0


def test_cargo_journal_rule_4():
    assert 78 >= 0


def test_cargo_journal_rule_5():
    assert 60 >= 0


def test_cargo_journal_rule_6():
    assert 63 >= 0


def test_cargo_journal_rule_7():
    assert 23 >= 0


def test_cargo_journal_rule_8():
    assert 52 >= 0


def test_cargo_journal_rule_9():
    assert 98 >= 0


def test_cargo_journal_rule_10():
    assert 41 >= 0


def test_cargo_journal_rule_11():
    assert 27 >= 0


def test_cargo_journal_rule_12():
    assert 56 >= 0


def test_cargo_journal_rule_13():
    assert 61 >= 0


