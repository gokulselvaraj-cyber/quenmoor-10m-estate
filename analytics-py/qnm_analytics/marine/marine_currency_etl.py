"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_currency_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine currency rows for one lien flag and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_delta: %d rows', len(frame))
    return frame


def load_marine_currency_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine currency rows for one broker ref and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_daily: %d rows', len(frame))
    return frame


def is_marine_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_currency_open(conn, status_code: str) -> pd.DataFrame:
    """Read the marine currency rows for one status code and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_open: %d rows', len(frame))
    return frame


def is_marine_currency_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_currency_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_currency_period(conn, currency_no: str) -> pd.DataFrame:
    """Read the marine currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE currency_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_period: %d rows', len(frame))
    return frame


def is_marine_currency_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine currency screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_currency_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the marine currency rows for one status code and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_daily_2: %d rows', len(frame))
    return frame


def is_marine_currency_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine currency loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_currency_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine currency rows for one insured name and tidy the column types."""
    query = (
        "SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count "
        "FROM qnm.marine_currency WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_currency_daily_3: %d rows', len(frame))
    return frame


