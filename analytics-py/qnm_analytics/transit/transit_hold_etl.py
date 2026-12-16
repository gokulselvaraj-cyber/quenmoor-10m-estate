"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_hold_period(conn, hold_no: str) -> pd.DataFrame:
    """Read the transit hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE hold_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_period: %d rows', len(frame))
    return frame


def load_transit_hold_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit hold rows for one net amount and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_delta: %d rows', len(frame))
    return frame


def load_transit_hold_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_delta_2: %d rows', len(frame))
    return frame


def load_transit_hold_open(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit hold rows for one transit ref and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_open: %d rows', len(frame))
    return frame


def load_transit_hold_open_2(conn, hold_no: str) -> pd.DataFrame:
    """Read the transit hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE hold_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_open_2: %d rows', len(frame))
    return frame


def load_transit_hold_open_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the transit hold rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE treaty_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_open_3: %d rows', len(frame))
    return frame


def load_transit_hold_open_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit hold rows for one created ts and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_open_4: %d rows', len(frame))
    return frame


def is_transit_hold_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit hold reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_hold_open_5(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_open_5: %d rows', len(frame))
    return frame


def load_transit_hold_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit hold rows for one currency code and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_daily: %d rows', len(frame))
    return frame


def load_transit_hold_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit hold rows for one net amount and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_daily_2: %d rows', len(frame))
    return frame


def load_transit_hold_daily_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit hold rows for one currency code and tidy the column types."""
    query = (
        "SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts "
        "FROM qnm.transit_hold WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_hold_daily_3: %d rows', len(frame))
    return frame


