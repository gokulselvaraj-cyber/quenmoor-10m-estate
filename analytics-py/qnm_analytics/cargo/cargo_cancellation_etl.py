"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_cancellation_period(conn, priority: int) -> pd.DataFrame:
    """Read the cargo cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_period: %d rows', len(frame))
    return frame


def is_cargo_cancellation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo cancellation recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_cancellation_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo cancellation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_daily: %d rows', len(frame))
    return frame


def load_cargo_cancellation_period_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the cargo cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE cancellation_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_period_2: %d rows', len(frame))
    return frame


def load_cargo_cancellation_period_3(conn, priority: int) -> pd.DataFrame:
    """Read the cargo cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_period_3: %d rows', len(frame))
    return frame


def is_cargo_cancellation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo cancellation approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_cancellation_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_delta: %d rows', len(frame))
    return frame


def load_cargo_cancellation_open(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the cargo cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE cancellation_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_open: %d rows', len(frame))
    return frame


def load_cargo_cancellation_period_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_period_4: %d rows', len(frame))
    return frame


def load_cargo_cancellation_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the cargo cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_open_2: %d rows', len(frame))
    return frame


def load_cargo_cancellation_delta_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the cargo cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority "
        "FROM qnm.cargo_cancellation WHERE cancellation_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_cancellation_delta_2: %d rows', len(frame))
    return frame


