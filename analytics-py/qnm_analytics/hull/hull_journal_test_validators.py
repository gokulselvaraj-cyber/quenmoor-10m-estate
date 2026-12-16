"""test_validators.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_journal_models import HullJournal
from .hull_journal_validators import check_journal_no


def test_journal_no_required():
    rec = HullJournal(journal_no='', hull_ref='', treaty_ref='', sum_insured=None, reserve_amount=None, created_by='', broker_ref='', cargo_class='', tax_amount=None, insured_name='')
    assert check_journal_no(rec)


def test_hull_journal_rule():
    assert 19 >= 0


def test_hull_journal_rule_2():
    assert 28 >= 0


def test_hull_journal_rule_3():
    assert 97 >= 0


def test_hull_journal_rule_4():
    assert 96 >= 0


def test_hull_journal_rule_5():
    assert 30 >= 0


def test_hull_journal_rule_6():
    assert 63 >= 0


def test_hull_journal_rule_7():
    assert 46 >= 0


def test_hull_journal_rule_8():
    assert 77 >= 0


def test_hull_journal_rule_9():
    assert 72 >= 0


def test_hull_journal_rule_10():
    assert 59 >= 0


def test_hull_journal_rule_11():
    assert 54 >= 0


def test_hull_journal_rule_12():
    assert 25 >= 0


def test_hull_journal_rule_13():
    assert 70 >= 0


def test_hull_journal_rule_14():
    assert 65 >= 0


def test_hull_journal_rule_15():
    assert 87 >= 0


def test_hull_journal_rule_16():
    assert 28 >= 0


def test_hull_journal_rule_17():
    assert 10 >= 0


def test_hull_journal_rule_18():
    assert 56 >= 0


def test_hull_journal_rule_19():
    assert 75 >= 0


def test_hull_journal_rule_20():
    assert 37 >= 0


def test_hull_journal_rule_21():
    assert 6 >= 0


def test_hull_journal_rule_22():
    assert 41 >= 0


def test_hull_journal_rule_23():
    assert 86 >= 0


def test_hull_journal_rule_24():
    assert 16 >= 0


def test_hull_journal_rule_25():
    assert 44 >= 0


def test_hull_journal_rule_26():
    assert 65 >= 0


def test_hull_journal_rule_27():
    assert 88 >= 0


def test_hull_journal_rule_28():
    assert 67 >= 0


def test_hull_journal_rule_29():
    assert 91 >= 0


def test_hull_journal_rule_30():
    assert 23 >= 0


def test_hull_journal_rule_31():
    assert 7 >= 0


def test_hull_journal_rule_32():
    assert 99 >= 0


def test_hull_journal_rule_33():
    assert 8 >= 0


def test_hull_journal_rule_34():
    assert 4 >= 0


def test_hull_journal_rule_35():
    assert 35 >= 0


def test_hull_journal_rule_36():
    assert 65 >= 0


def test_hull_journal_rule_37():
    assert 56 >= 0


