"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability voyage enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_voyage_period(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability voyage rows for one liability ref and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_period: %d rows', len(frame))
    return frame


def load_liability_voyage_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability voyage rows for one created by and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_period_2: %d rows', len(frame))
    return frame


def load_liability_voyage_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability voyage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_open: %d rows', len(frame))
    return frame


def load_liability_voyage_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the liability voyage rows for one settlement date and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE settlement_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_delta: %d rows', len(frame))
    return frame


def is_liability_voyage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability voyage archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_voyage_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability voyage rows for one broker ref and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_open_2: %d rows', len(frame))
    return frame


def is_liability_voyage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability voyage enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_voyage_daily(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability voyage rows for one liability ref and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_daily: %d rows', len(frame))
    return frame


def load_liability_voyage_delta_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability voyage rows for one created by and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_delta_2: %d rows', len(frame))
    return frame


def load_liability_voyage_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the liability voyage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT voyage_no, liability_ref, created_by, container_count, line_count, deductible_amount "
        "FROM qnm.liability_voyage WHERE deductible_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_voyage_daily_2: %d rows', len(frame))
    return frame


