"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_route_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull route rows for one effective date and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_open: %d rows', len(frame))
    return frame


def load_hull_route_daily(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull route rows for one hull ref and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_daily: %d rows', len(frame))
    return frame


def is_hull_route_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull route extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_route_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull route rows for one effective date and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_delta: %d rows', len(frame))
    return frame


def load_hull_route_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull route rows for one settlement date and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_delta_2: %d rows', len(frame))
    return frame


def is_hull_route_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull route archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_route_delta_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull route rows for one gross amount and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_delta_3: %d rows', len(frame))
    return frame


def is_hull_route_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull route approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_route_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull route extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_route_delta_4(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull route rows for one sum insured and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_delta_4: %d rows', len(frame))
    return frame


def load_hull_route_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull route rows for one sum insured and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_period: %d rows', len(frame))
    return frame


def load_hull_route_daily_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull route rows for one gross amount and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_daily_2: %d rows', len(frame))
    return frame


def load_hull_route_delta_5(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull route rows for one settlement date and tidy the column types."""
    query = (
        "SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date "
        "FROM qnm.hull_route WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_route_delta_5: %d rows', len(frame))
    return frame


