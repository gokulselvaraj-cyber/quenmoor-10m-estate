"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_vessel_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_vessel_delta(conn, vessel_no: str) -> pd.DataFrame:
    """Read the broker vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE vessel_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_delta: %d rows', len(frame))
    return frame


def load_broker_vessel_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker vessel rows for one currency code and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_open: %d rows', len(frame))
    return frame


def load_broker_vessel_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker vessel rows for one updated ts and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_daily: %d rows', len(frame))
    return frame


def load_broker_vessel_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker vessel rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_daily_2: %d rows', len(frame))
    return frame


def load_broker_vessel_daily_3(conn, vessel_no: str) -> pd.DataFrame:
    """Read the broker vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE vessel_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_daily_3: %d rows', len(frame))
    return frame


def load_broker_vessel_period(conn, priority: int) -> pd.DataFrame:
    """Read the broker vessel rows for one priority and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_period: %d rows', len(frame))
    return frame


def load_broker_vessel_daily_4(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker vessel rows for one approved flag and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_daily_4: %d rows', len(frame))
    return frame


def load_broker_vessel_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the broker vessel rows for one priority and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_period_2: %d rows', len(frame))
    return frame


def load_broker_vessel_period_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker vessel rows for one updated ts and tidy the column types."""
    query = (
        "SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority "
        "FROM qnm.broker_vessel WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_vessel_period_3: %d rows', len(frame))
    return frame


def is_broker_vessel_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker vessel allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


