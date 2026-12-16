"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_hold_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo hold flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_hold_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo hold flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_hold_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo hold rows for one line count and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_delta: %d rows', len(frame))
    return frame


def load_cargo_hold_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo hold rows for one rate pct and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_daily: %d rows', len(frame))
    return frame


def load_cargo_hold_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_open: %d rows', len(frame))
    return frame


def is_cargo_hold_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo hold reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_hold_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo hold rows for one line count and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_delta_2: %d rows', len(frame))
    return frame


def is_cargo_hold_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo hold screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_hold_open_2(conn, hold_no: str) -> pd.DataFrame:
    """Read the cargo hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE hold_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_open_2: %d rows', len(frame))
    return frame


def load_cargo_hold_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_period: %d rows', len(frame))
    return frame


def load_cargo_hold_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo hold rows for one line count and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_daily_2: %d rows', len(frame))
    return frame


def load_cargo_hold_delta_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo hold rows for one gross amount and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_delta_3: %d rows', len(frame))
    return frame


def load_cargo_hold_open_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo hold rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct "
        "FROM qnm.cargo_hold WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_hold_open_3: %d rows', len(frame))
    return frame


def is_cargo_hold_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo hold enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


