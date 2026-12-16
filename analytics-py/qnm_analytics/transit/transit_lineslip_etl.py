"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_lineslip_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit lineslip re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_lineslip_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit lineslip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_period: %d rows', len(frame))
    return frame


def is_transit_lineslip_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_lineslip_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit lineslip reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_lineslip_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit lineslip reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_lineslip_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit lineslip rows for one effective date and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_daily: %d rows', len(frame))
    return frame


def load_transit_lineslip_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit lineslip rows for one settlement date and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_open: %d rows', len(frame))
    return frame


def is_transit_lineslip_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit lineslip recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_lineslip_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit lineslip allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_lineslip_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit lineslip rows for one cargo class and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_open_2: %d rows', len(frame))
    return frame


def is_transit_lineslip_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit lineslip archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_lineslip_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit lineslip reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_lineslip_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit lineslip rows for one priority and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_daily_2: %d rows', len(frame))
    return frame


def load_transit_lineslip_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit lineslip rows for one created ts and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_period_2: %d rows', len(frame))
    return frame


def load_transit_lineslip_period_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit lineslip rows for one effective date and tidy the column types."""
    query = (
        "SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class "
        "FROM qnm.transit_lineslip WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_lineslip_period_3: %d rows', len(frame))
    return frame


