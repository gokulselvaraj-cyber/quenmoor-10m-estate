"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_accumulation_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker accumulation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_daily: %d rows', len(frame))
    return frame


def is_broker_accumulation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker accumulation reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_accumulation_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker accumulation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_period: %d rows', len(frame))
    return frame


def is_broker_accumulation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker accumulation loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_accumulation_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the broker accumulation rows for one line count and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_period_2: %d rows', len(frame))
    return frame


def is_broker_accumulation_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker accumulation posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_accumulation_period_3(conn, container_count: int) -> pd.DataFrame:
    """Read the broker accumulation rows for one container count and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_period_3: %d rows', len(frame))
    return frame


def load_broker_accumulation_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the broker accumulation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE expiry_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_daily_2: %d rows', len(frame))
    return frame


def load_broker_accumulation_daily_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker accumulation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code "
        "FROM qnm.broker_accumulation WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_accumulation_daily_3: %d rows', len(frame))
    return frame


