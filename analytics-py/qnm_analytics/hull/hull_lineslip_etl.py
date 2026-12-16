"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_lineslip_delta(conn, lineslip_no: str) -> pd.DataFrame:
    """Read the hull lineslip rows for one lineslip no and tidy the column types."""
    query = (
        "SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class "
        "FROM qnm.hull_lineslip WHERE lineslip_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lineslip_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_lineslip_delta: %d rows', len(frame))
    return frame


def is_hull_lineslip_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_lineslip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_lineslip_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull lineslip rows for one cargo class and tidy the column types."""
    query = (
        "SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class "
        "FROM qnm.hull_lineslip WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_lineslip_period: %d rows', len(frame))
    return frame


def is_hull_lineslip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_lineslip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull lineslip extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_lineslip_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull lineslip rows for one sum insured and tidy the column types."""
    query = (
        "SELECT lineslip_no, hull_ref, tax_amount, port_of_discharge, approved_flag, cargo_class "
        "FROM qnm.hull_lineslip WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_lineslip_delta_2: %d rows', len(frame))
    return frame


def is_hull_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


