"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_tariff_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo tariff posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_tariff_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo tariff posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_tariff_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo tariff rows for one settlement date and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_daily: %d rows', len(frame))
    return frame


def load_cargo_tariff_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_period: %d rows', len(frame))
    return frame


def load_cargo_tariff_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo tariff rows for one line count and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_period_2: %d rows', len(frame))
    return frame


def load_cargo_tariff_period_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_period_3: %d rows', len(frame))
    return frame


def is_cargo_tariff_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo tariff flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_tariff_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo tariff rows for one cargo class and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_open: %d rows', len(frame))
    return frame


def load_cargo_tariff_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo tariff rows for one line count and tidy the column types."""
    query = (
        "SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count "
        "FROM qnm.cargo_tariff WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_tariff_open_2: %d rows', len(frame))
    return frame


