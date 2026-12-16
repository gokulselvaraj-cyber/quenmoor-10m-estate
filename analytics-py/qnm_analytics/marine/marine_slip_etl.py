"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_slip_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine slip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_period: %d rows', len(frame))
    return frame


def load_marine_slip_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine slip rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_daily: %d rows', len(frame))
    return frame


def is_marine_slip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_slip_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine slip rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_open: %d rows', len(frame))
    return frame


def load_marine_slip_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the marine slip rows for one line count and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_period_2: %d rows', len(frame))
    return frame


def load_marine_slip_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the marine slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_period_3: %d rows', len(frame))
    return frame


def load_marine_slip_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine slip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_open_2: %d rows', len(frame))
    return frame


def load_marine_slip_open_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine slip rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_open_3: %d rows', len(frame))
    return frame


def load_marine_slip_daily_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine slip rows for one marine ref and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_daily_2: %d rows', len(frame))
    return frame


def is_marine_slip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_slip_period_4(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine slip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name "
        "FROM qnm.marine_slip WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_slip_period_4: %d rows', len(frame))
    return frame


