"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_statement_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the transit statement rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE port_of_discharge = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_transit_statement_period: %d rows', len(frame))
    return frame


def is_transit_statement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit statement enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_statement_daily(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit statement rows for one transit ref and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    log.info('load_transit_statement_daily: %d rows', len(frame))
    return frame


def load_transit_statement_period_2(conn, statement_no: str) -> pd.DataFrame:
    """Read the transit statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE statement_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    log.info('load_transit_statement_period_2: %d rows', len(frame))
    return frame


def load_transit_statement_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit statement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_transit_statement_daily_2: %d rows', len(frame))
    return frame


def is_transit_statement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit statement screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_statement_period_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit statement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_transit_statement_period_3: %d rows', len(frame))
    return frame


def load_transit_statement_period_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit statement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_transit_statement_period_4: %d rows', len(frame))
    return frame


def is_transit_statement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit statement reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_statement_period_5(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit statement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag "
        "FROM qnm.transit_statement WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_transit_statement_period_5: %d rows', len(frame))
    return frame


