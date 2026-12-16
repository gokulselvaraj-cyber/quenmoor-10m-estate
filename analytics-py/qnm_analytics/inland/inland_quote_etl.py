"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_quote_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland quote reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_quote_period(conn, quote_no: str) -> pd.DataFrame:
    """Read the inland quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref "
        "FROM qnm.inland_quote WHERE quote_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_quote_period: %d rows', len(frame))
    return frame


def is_inland_quote_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland quote flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_quote_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the inland quote rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref "
        "FROM qnm.inland_quote WHERE treaty_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_quote_delta: %d rows', len(frame))
    return frame


def load_inland_quote_open(conn, line_count: int) -> pd.DataFrame:
    """Read the inland quote rows for one line count and tidy the column types."""
    query = (
        "SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref "
        "FROM qnm.inland_quote WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_quote_open: %d rows', len(frame))
    return frame


def load_inland_quote_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref "
        "FROM qnm.inland_quote WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_quote_open_2: %d rows', len(frame))
    return frame


