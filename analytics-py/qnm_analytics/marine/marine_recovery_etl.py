"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_recovery_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine recovery enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_recovery_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine recovery reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_recovery_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine recovery approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_recovery_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine recovery approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_recovery_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine recovery allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_recovery_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine recovery rows for one updated ts and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_daily: %d rows', len(frame))
    return frame


def load_marine_recovery_open(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine recovery rows for one marine ref and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_open: %d rows', len(frame))
    return frame


def load_marine_recovery_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the marine recovery rows for one container count and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_daily_2: %d rows', len(frame))
    return frame


def is_marine_recovery_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine recovery re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine recovery validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_recovery_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine recovery screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_recovery_open_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine recovery rows for one updated ts and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_open_2: %d rows', len(frame))
    return frame


def load_marine_recovery_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_period: %d rows', len(frame))
    return frame


def load_marine_recovery_period_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine recovery rows for one settlement date and tidy the column types."""
    query = (
        "SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code "
        "FROM qnm.marine_recovery WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_recovery_period_2: %d rows', len(frame))
    return frame


def is_marine_recovery_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine recovery extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


