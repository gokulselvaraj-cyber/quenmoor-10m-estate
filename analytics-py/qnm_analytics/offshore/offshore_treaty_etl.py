"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_treaty_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_daily: %d rows', len(frame))
    return frame


def load_offshore_treaty_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the offshore treaty rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE treaty_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_open: %d rows', len(frame))
    return frame


def load_offshore_treaty_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore treaty rows for one peril code and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_daily_2: %d rows', len(frame))
    return frame


def load_offshore_treaty_daily_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the offshore treaty rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE treaty_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_daily_3: %d rows', len(frame))
    return frame


def is_offshore_treaty_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore treaty approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_treaty_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore treaty rows for one quantity and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_delta: %d rows', len(frame))
    return frame


def is_offshore_treaty_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore treaty screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_treaty_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore treaty rows for one created ts and tidy the column types."""
    query = (
        "SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by "
        "FROM qnm.offshore_treaty WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_treaty_open_2: %d rows', len(frame))
    return frame


