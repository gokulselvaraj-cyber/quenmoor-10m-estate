"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_currency_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance currency rows for one updated ts and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_open: %d rows', len(frame))
    return frame


def is_reinsurance_currency_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance currency flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_currency_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance currency re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_currency_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the reinsurance currency rows for one settlement date and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE settlement_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_period: %d rows', len(frame))
    return frame


def load_reinsurance_currency_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance currency rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_delta: %d rows', len(frame))
    return frame


def load_reinsurance_currency_open_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance currency rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_currency_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance currency extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_currency_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the reinsurance currency rows for one priority and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE priority = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_currency_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the reinsurance currency rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority "
        "FROM qnm.reinsurance_currency WHERE voyage_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_currency_daily: %d rows', len(frame))
    return frame


