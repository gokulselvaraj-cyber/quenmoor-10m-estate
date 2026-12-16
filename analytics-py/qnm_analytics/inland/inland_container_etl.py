"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_container_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland container validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_container_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland container rows for one created ts and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_period: %d rows', len(frame))
    return frame


def is_inland_container_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland container approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_container_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland container rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_period_2: %d rows', len(frame))
    return frame


def load_inland_container_period_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland container rows for one inland ref and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_period_3: %d rows', len(frame))
    return frame


def is_inland_container_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland container recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_container_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland container rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_daily: %d rows', len(frame))
    return frame


def load_inland_container_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland container rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_daily_2: %d rows', len(frame))
    return frame


def load_inland_container_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland container rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_open: %d rows', len(frame))
    return frame


def load_inland_container_period_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland container rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_period_4: %d rows', len(frame))
    return frame


def load_inland_container_delta(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland container rows for one inland ref and tidy the column types."""
    query = (
        "SELECT container_no, inland_ref, voyage_ref, deductible_amount, cargo_class, gross_amount "
        "FROM qnm.inland_container WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_container_delta: %d rows', len(frame))
    return frame


