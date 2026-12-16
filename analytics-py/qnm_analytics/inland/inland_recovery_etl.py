"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_recovery_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland recovery rows for one broker ref and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_period: %d rows', len(frame))
    return frame


def load_inland_recovery_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland recovery rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_daily: %d rows', len(frame))
    return frame


def is_inland_recovery_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland recovery extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_recovery_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the inland recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_delta: %d rows', len(frame))
    return frame


def load_inland_recovery_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland recovery rows for one expiry date and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_daily_2: %d rows', len(frame))
    return frame


def load_inland_recovery_daily_3(conn, recovery_no: str) -> pd.DataFrame:
    """Read the inland recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE recovery_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_daily_3: %d rows', len(frame))
    return frame


def load_inland_recovery_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland recovery rows for one broker ref and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_period_2: %d rows', len(frame))
    return frame


def load_inland_recovery_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the inland recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date "
        "FROM qnm.inland_recovery WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_recovery_delta_2: %d rows', len(frame))
    return frame


