"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_statement_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull statement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_daily: %d rows', len(frame))
    return frame


def load_hull_statement_daily_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull statement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_daily_2: %d rows', len(frame))
    return frame


def is_hull_statement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull statement reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_statement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull statement recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_statement_period(conn, country_code: str) -> pd.DataFrame:
    """Read the hull statement rows for one country code and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_period: %d rows', len(frame))
    return frame


def is_hull_statement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull statement reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_statement_delta(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull statement rows for one hull ref and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_delta: %d rows', len(frame))
    return frame


def load_hull_statement_daily_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull statement rows for one created ts and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_daily_3: %d rows', len(frame))
    return frame


def load_hull_statement_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the hull statement rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE port_of_discharge = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_period_2: %d rows', len(frame))
    return frame


def load_hull_statement_period_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull statement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref "
        "FROM qnm.hull_statement WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_statement_period_3: %d rows', len(frame))
    return frame


