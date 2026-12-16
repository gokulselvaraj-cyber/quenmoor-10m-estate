"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_recovery_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull recovery allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_recovery_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull recovery re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_recovery_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_recovery_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the hull recovery rows for one broker ref and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE broker_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_period: %d rows', len(frame))
    return frame


def load_hull_recovery_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull recovery rows for one peril code and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_open: %d rows', len(frame))
    return frame


def load_hull_recovery_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull recovery rows for one peril code and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_daily: %d rows', len(frame))
    return frame


def load_hull_recovery_delta(conn, recovery_no: str) -> pd.DataFrame:
    """Read the hull recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE recovery_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_delta: %d rows', len(frame))
    return frame


def load_hull_recovery_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull recovery rows for one sum insured and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_open_2: %d rows', len(frame))
    return frame


def is_hull_recovery_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull recovery archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_recovery_delta_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull recovery rows for one hull ref and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_delta_2: %d rows', len(frame))
    return frame


def load_hull_recovery_open_3(conn, country_code: str) -> pd.DataFrame:
    """Read the hull recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_open_3: %d rows', len(frame))
    return frame


def load_hull_recovery_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull recovery rows for one peril code and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_delta_3: %d rows', len(frame))
    return frame


def is_hull_recovery_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull recovery reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_recovery_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the hull recovery rows for one peril code and tidy the column types."""
    query = (
        "SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code "
        "FROM qnm.hull_recovery WHERE peril_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_recovery_daily_2: %d rows', len(frame))
    return frame


