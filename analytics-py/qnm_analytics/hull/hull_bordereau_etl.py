"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_bordereau_daily(conn, priority: int) -> pd.DataFrame:
    """Read the hull bordereau rows for one priority and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_bordereau_daily: %d rows', len(frame))
    return frame


def load_hull_bordereau_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull bordereau rows for one port of loading and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_hull_bordereau_period: %d rows', len(frame))
    return frame


def is_hull_bordereau_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull bordereau extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull bordereau validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_bordereau_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull bordereau rows for one currency code and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_hull_bordereau_period_2: %d rows', len(frame))
    return frame


def load_hull_bordereau_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the hull bordereau rows for one priority and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_bordereau_daily_2: %d rows', len(frame))
    return frame


def is_hull_bordereau_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull bordereau re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_bordereau_daily_3(conn, priority: int) -> pd.DataFrame:
    """Read the hull bordereau rows for one priority and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_bordereau_daily_3: %d rows', len(frame))
    return frame


def is_hull_bordereau_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull bordereau loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_bordereau_open(conn, status_code: str) -> pd.DataFrame:
    """Read the hull bordereau rows for one status code and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_hull_bordereau_open: %d rows', len(frame))
    return frame


def load_hull_bordereau_period_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull bordereau rows for one port of loading and tidy the column types."""
    query = (
        "SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email "
        "FROM qnm.hull_bordereau WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_hull_bordereau_period_3: %d rows', len(frame))
    return frame


