"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_carrier_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull carrier rows for one cargo class and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_open: %d rows', len(frame))
    return frame


def load_hull_carrier_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull carrier rows for one peril code and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_open_2: %d rows', len(frame))
    return frame


def is_hull_carrier_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull carrier screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_carrier_open_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull carrier rows for one expiry date and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_open_3: %d rows', len(frame))
    return frame


def load_hull_carrier_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull carrier rows for one expiry date and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_daily: %d rows', len(frame))
    return frame


def load_hull_carrier_open_4(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull carrier rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_open_4: %d rows', len(frame))
    return frame


def is_hull_carrier_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull carrier validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_carrier_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull carrier rows for one lien flag and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_daily_2: %d rows', len(frame))
    return frame


def load_hull_carrier_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull carrier rows for one insured name and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_daily_3: %d rows', len(frame))
    return frame


def load_hull_carrier_daily_4(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull carrier rows for one effective date and tidy the column types."""
    query = (
        "SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count "
        "FROM qnm.hull_carrier WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_carrier_daily_4: %d rows', len(frame))
    return frame


def is_hull_carrier_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull carrier enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


