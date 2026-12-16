"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_vessel_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the transit vessel rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE reserve_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_open: %d rows', len(frame))
    return frame


def load_transit_vessel_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit vessel rows for one effective date and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_open_2: %d rows', len(frame))
    return frame


def load_transit_vessel_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the transit vessel rows for one country code and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_delta: %d rows', len(frame))
    return frame


def load_transit_vessel_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the transit vessel rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE reserve_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_daily: %d rows', len(frame))
    return frame


def load_transit_vessel_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit vessel rows for one effective date and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_delta_2: %d rows', len(frame))
    return frame


def load_transit_vessel_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit vessel rows for one created ts and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_delta_3: %d rows', len(frame))
    return frame


def load_transit_vessel_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit vessel rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_daily_2: %d rows', len(frame))
    return frame


def load_transit_vessel_delta_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit vessel rows for one contact email and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_delta_4: %d rows', len(frame))
    return frame


def load_transit_vessel_delta_5(conn, country_code: str) -> pd.DataFrame:
    """Read the transit vessel rows for one country code and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_delta_5: %d rows', len(frame))
    return frame


def load_transit_vessel_open_3(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit vessel rows for one transit ref and tidy the column types."""
    query = (
        "SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount "
        "FROM qnm.transit_vessel WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_vessel_open_3: %d rows', len(frame))
    return frame


