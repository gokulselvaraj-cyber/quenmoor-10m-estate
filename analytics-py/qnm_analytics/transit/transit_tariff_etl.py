"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_tariff_daily(conn, tariff_no: str) -> pd.DataFrame:
    """Read the transit tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count "
        "FROM qnm.transit_tariff WHERE tariff_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_tariff_daily: %d rows', len(frame))
    return frame


def load_transit_tariff_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the transit tariff rows for one quantity and tidy the column types."""
    query = (
        "SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count "
        "FROM qnm.transit_tariff WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_tariff_daily_2: %d rows', len(frame))
    return frame


def load_transit_tariff_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit tariff rows for one approved flag and tidy the column types."""
    query = (
        "SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count "
        "FROM qnm.transit_tariff WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_tariff_delta: %d rows', len(frame))
    return frame


def load_transit_tariff_period(conn, country_code: str) -> pd.DataFrame:
    """Read the transit tariff rows for one country code and tidy the column types."""
    query = (
        "SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count "
        "FROM qnm.transit_tariff WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_tariff_period: %d rows', len(frame))
    return frame


def load_transit_tariff_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit tariff rows for one priority and tidy the column types."""
    query = (
        "SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count "
        "FROM qnm.transit_tariff WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_tariff_delta_2: %d rows', len(frame))
    return frame


