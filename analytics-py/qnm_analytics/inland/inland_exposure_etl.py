"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_exposure_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exposure approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_exposure_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland exposure rows for one created ts and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_delta: %d rows', len(frame))
    return frame


def is_inland_exposure_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland exposure enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_exposure_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland exposure rows for one broker ref and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_open: %d rows', len(frame))
    return frame


def load_inland_exposure_daily(conn, exposure_no: str) -> pd.DataFrame:
    """Read the inland exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE exposure_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_daily: %d rows', len(frame))
    return frame


def load_inland_exposure_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_daily_2: %d rows', len(frame))
    return frame


def load_inland_exposure_period(conn, exposure_no: str) -> pd.DataFrame:
    """Read the inland exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE exposure_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_period: %d rows', len(frame))
    return frame


def is_inland_exposure_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland exposure flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_exposure_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland exposure extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_exposure_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland exposure reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_exposure_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland exposure rows for one peril code and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_open_2: %d rows', len(frame))
    return frame


def load_inland_exposure_daily_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland exposure rows for one created ts and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_daily_3: %d rows', len(frame))
    return frame


def is_inland_exposure_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland exposure loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_exposure_period_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland exposure rows for one inland ref and tidy the column types."""
    query = (
        "SELECT exposure_no, inland_ref, reserve_amount, contact_email, settlement_date, expiry_date "
        "FROM qnm.inland_exposure WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_exposure_period_2: %d rows', len(frame))
    return frame


