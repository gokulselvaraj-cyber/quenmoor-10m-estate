"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_voyage_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the transit voyage rows for one country code and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_transit_voyage_delta: %d rows', len(frame))
    return frame


def is_transit_voyage_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit voyage allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_voyage_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit voyage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_voyage_period: %d rows', len(frame))
    return frame


def load_transit_voyage_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the transit voyage rows for one country code and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_transit_voyage_period_2: %d rows', len(frame))
    return frame


def is_transit_voyage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit voyage reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_voyage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit voyage enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_voyage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit voyage posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit voyage recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_voyage_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the transit voyage rows for one line count and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_transit_voyage_daily: %d rows', len(frame))
    return frame


def load_transit_voyage_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit voyage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_transit_voyage_delta_2: %d rows', len(frame))
    return frame


def load_transit_voyage_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit voyage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_voyage_daily_2: %d rows', len(frame))
    return frame


def load_transit_voyage_daily_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit voyage rows for one contact email and tidy the column types."""
    query = (
        "SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code "
        "FROM qnm.transit_voyage WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_transit_voyage_daily_3: %d rows', len(frame))
    return frame


