"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_currency_open(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet currency rows for one status code and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_open: %d rows', len(frame))
    return frame


def load_fleet_currency_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet currency rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_period: %d rows', len(frame))
    return frame


def is_fleet_currency_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet currency extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_currency_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet currency rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_delta: %d rows', len(frame))
    return frame


def load_fleet_currency_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the fleet currency rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE deductible_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_open_2: %d rows', len(frame))
    return frame


def load_fleet_currency_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet currency rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_period_2: %d rows', len(frame))
    return frame


def load_fleet_currency_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the fleet currency rows for one created by and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE created_by = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_open_3: %d rows', len(frame))
    return frame


def load_fleet_currency_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet currency rows for one quantity and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_period_3: %d rows', len(frame))
    return frame


def load_fleet_currency_open_4(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the fleet currency rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE deductible_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_open_4: %d rows', len(frame))
    return frame


def load_fleet_currency_daily(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet currency rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_daily: %d rows', len(frame))
    return frame


def load_fleet_currency_delta_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet currency rows for one currency code and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_delta_2: %d rows', len(frame))
    return frame


def load_fleet_currency_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet currency rows for one quantity and tidy the column types."""
    query = (
        "SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag "
        "FROM qnm.fleet_currency WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_currency_daily_2: %d rows', len(frame))
    return frame


