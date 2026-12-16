"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_exclusion_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one created by and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE created_by = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_fleet_exclusion_daily: %d rows', len(frame))
    return frame


def load_fleet_exclusion_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet exclusion rows for one lien flag and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_fleet_exclusion_period: %d rows', len(frame))
    return frame


def is_fleet_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet exclusion extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_exclusion_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one status code and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_fleet_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_fleet_exclusion_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet exclusion rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_exclusion_open: %d rows', len(frame))
    return frame


def load_fleet_exclusion_open_2(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE exclusion_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_fleet_exclusion_open_2: %d rows', len(frame))
    return frame


def load_fleet_exclusion_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet exclusion rows for one container count and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_fleet_exclusion_period_2: %d rows', len(frame))
    return frame


def is_fleet_exclusion_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet exclusion reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_exclusion_daily_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_exclusion_daily_3: %d rows', len(frame))
    return frame


def load_fleet_exclusion_period_3(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE exclusion_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_fleet_exclusion_period_3: %d rows', len(frame))
    return frame


def load_fleet_exclusion_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one created by and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE created_by = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_fleet_exclusion_open_3: %d rows', len(frame))
    return frame


def load_fleet_exclusion_period_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet exclusion rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_exclusion_period_4: %d rows', len(frame))
    return frame


def is_fleet_exclusion_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet exclusion archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_exclusion_open_4(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the fleet exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by "
        "FROM qnm.fleet_exclusion WHERE exclusion_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    log.info('load_fleet_exclusion_open_4: %d rows', len(frame))
    return frame


