"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_reserve_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit reserve rows for one settlement date and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_transit_reserve_delta: %d rows', len(frame))
    return frame


def load_transit_reserve_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit reserve rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_reserve_daily: %d rows', len(frame))
    return frame


def is_transit_reserve_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit reserve archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_reserve_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reserve archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_reserve_delta_2(conn, reserve_no: str) -> pd.DataFrame:
    """Read the transit reserve rows for one reserve no and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE reserve_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_no,))
    log.info('load_transit_reserve_delta_2: %d rows', len(frame))
    return frame


def is_transit_reserve_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit reserve posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_reserve_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit reserve rows for one settlement date and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_transit_reserve_open: %d rows', len(frame))
    return frame


def load_transit_reserve_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit reserve rows for one rate pct and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_transit_reserve_open_2: %d rows', len(frame))
    return frame


def load_transit_reserve_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the transit reserve rows for one peril code and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE peril_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_transit_reserve_period: %d rows', len(frame))
    return frame


def load_transit_reserve_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the transit reserve rows for one peril code and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE peril_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_transit_reserve_delta_3: %d rows', len(frame))
    return frame


def load_transit_reserve_period_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit reserve rows for one approved flag and tidy the column types."""
    query = (
        "SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count "
        "FROM qnm.transit_reserve WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_transit_reserve_period_2: %d rows', len(frame))
    return frame


