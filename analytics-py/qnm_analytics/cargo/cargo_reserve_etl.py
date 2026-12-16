"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_reserve_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo reserve rows for one expiry date and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_daily: %d rows', len(frame))
    return frame


def load_cargo_reserve_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo reserve rows for one broker ref and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_open: %d rows', len(frame))
    return frame


def load_cargo_reserve_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo reserve rows for one broker ref and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_period: %d rows', len(frame))
    return frame


def is_cargo_reserve_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo reserve re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_reserve_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo reserve validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_reserve_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo reserve rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_period_2: %d rows', len(frame))
    return frame


def load_cargo_reserve_open_2(conn, reserve_no: str) -> pd.DataFrame:
    """Read the cargo reserve rows for one reserve no and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE reserve_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_open_2: %d rows', len(frame))
    return frame


def load_cargo_reserve_daily_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo reserve rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_daily_2: %d rows', len(frame))
    return frame


def is_cargo_reserve_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo reserve recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_reserve_daily_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo reserve rows for one created ts and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_daily_3: %d rows', len(frame))
    return frame


def load_cargo_reserve_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo reserve rows for one net amount and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_delta: %d rows', len(frame))
    return frame


def load_cargo_reserve_period_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo reserve rows for one settlement date and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_period_3: %d rows', len(frame))
    return frame


def is_cargo_reserve_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo reserve allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_reserve_period_4(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the cargo reserve rows for one port of loading and tidy the column types."""
    query = (
        "SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct "
        "FROM qnm.cargo_reserve WHERE port_of_loading = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_reserve_period_4: %d rows', len(frame))
    return frame


