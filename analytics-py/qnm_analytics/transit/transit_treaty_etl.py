"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_treaty_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit treaty rows for one gross amount and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_transit_treaty_daily: %d rows', len(frame))
    return frame


def load_transit_treaty_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_treaty_delta: %d rows', len(frame))
    return frame


def load_transit_treaty_delta_2(conn, treaty_no: str) -> pd.DataFrame:
    """Read the transit treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE treaty_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_transit_treaty_delta_2: %d rows', len(frame))
    return frame


def load_transit_treaty_period(conn, priority: int) -> pd.DataFrame:
    """Read the transit treaty rows for one priority and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_transit_treaty_period: %d rows', len(frame))
    return frame


def load_transit_treaty_open(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit treaty rows for one gross amount and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_transit_treaty_open: %d rows', len(frame))
    return frame


def load_transit_treaty_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the transit treaty rows for one container count and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_transit_treaty_daily_2: %d rows', len(frame))
    return frame


def load_transit_treaty_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_treaty_daily_3: %d rows', len(frame))
    return frame


def load_transit_treaty_open_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one transit ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    log.info('load_transit_treaty_open_2: %d rows', len(frame))
    return frame


def load_transit_treaty_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_treaty_period_2: %d rows', len(frame))
    return frame


def load_transit_treaty_period_3(conn, priority: int) -> pd.DataFrame:
    """Read the transit treaty rows for one priority and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_transit_treaty_period_3: %d rows', len(frame))
    return frame


def load_transit_treaty_delta_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_treaty_delta_3: %d rows', len(frame))
    return frame


def is_transit_treaty_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit treaty reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_treaty_period_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit treaty rows for one gross amount and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_transit_treaty_period_4: %d rows', len(frame))
    return frame


def load_transit_treaty_daily_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_treaty_daily_4: %d rows', len(frame))
    return frame


def load_transit_treaty_period_5(conn, created_by: str) -> pd.DataFrame:
    """Read the transit treaty rows for one created by and tidy the column types."""
    query = (
        "SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority "
        "FROM qnm.transit_treaty WHERE created_by = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_transit_treaty_period_5: %d rows', len(frame))
    return frame


