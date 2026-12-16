"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_tariff_open(conn, country_code: str) -> pd.DataFrame:
    """Read the hull tariff rows for one country code and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_open: %d rows', len(frame))
    return frame


def load_hull_tariff_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull tariff rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_period: %d rows', len(frame))
    return frame


def is_hull_tariff_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull tariff screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_tariff_open_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull tariff rows for one hull ref and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_open_2: %d rows', len(frame))
    return frame


def load_hull_tariff_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull tariff rows for one created ts and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_daily: %d rows', len(frame))
    return frame


def load_hull_tariff_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the hull tariff rows for one country code and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_period_2: %d rows', len(frame))
    return frame


def load_hull_tariff_open_3(conn, container_count: int) -> pd.DataFrame:
    """Read the hull tariff rows for one container count and tidy the column types."""
    query = (
        "SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count "
        "FROM qnm.hull_tariff WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_tariff_open_3: %d rows', len(frame))
    return frame


def is_hull_tariff_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull tariff allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


