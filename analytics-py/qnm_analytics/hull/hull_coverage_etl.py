"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_coverage_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull coverage rows for one rate pct and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_period: %d rows', len(frame))
    return frame


def load_hull_coverage_period_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull coverage rows for one settlement date and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_period_2: %d rows', len(frame))
    return frame


def is_hull_coverage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull coverage approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_coverage_daily(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull coverage rows for one hull ref and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_daily: %d rows', len(frame))
    return frame


def load_hull_coverage_delta(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull coverage rows for one hull ref and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_delta: %d rows', len(frame))
    return frame


def load_hull_coverage_period_3(conn, country_code: str) -> pd.DataFrame:
    """Read the hull coverage rows for one country code and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_period_3: %d rows', len(frame))
    return frame


def load_hull_coverage_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull coverage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_daily_2: %d rows', len(frame))
    return frame


def is_hull_coverage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull coverage reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_coverage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull coverage validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_coverage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull coverage re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_coverage_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the hull coverage rows for one line count and tidy the column types."""
    query = (
        "SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code "
        "FROM qnm.hull_coverage WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_coverage_delta_2: %d rows', len(frame))
    return frame


