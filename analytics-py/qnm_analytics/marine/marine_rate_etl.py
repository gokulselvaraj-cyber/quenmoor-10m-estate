"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_rate_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts "
        "FROM qnm.marine_rate WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_rate_delta: %d rows', len(frame))
    return frame


def load_marine_rate_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the marine rate rows for one currency code and tidy the column types."""
    query = (
        "SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts "
        "FROM qnm.marine_rate WHERE currency_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_rate_daily: %d rows', len(frame))
    return frame


def load_marine_rate_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine rate rows for one broker ref and tidy the column types."""
    query = (
        "SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts "
        "FROM qnm.marine_rate WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_rate_delta_2: %d rows', len(frame))
    return frame


def is_marine_rate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine rate loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_rate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine rate extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_rate_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the marine rate rows for one currency code and tidy the column types."""
    query = (
        "SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts "
        "FROM qnm.marine_rate WHERE currency_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_rate_period: %d rows', len(frame))
    return frame


def load_marine_rate_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine rate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts "
        "FROM qnm.marine_rate WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_rate_period_2: %d rows', len(frame))
    return frame


