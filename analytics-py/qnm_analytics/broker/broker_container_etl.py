"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_container_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker container rows for one rate pct and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_period: %d rows', len(frame))
    return frame


def is_broker_container_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker container screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_container_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker container rows for one gross amount and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_delta: %d rows', len(frame))
    return frame


def load_broker_container_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker container rows for one broker ref and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_open: %d rows', len(frame))
    return frame


def load_broker_container_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker container rows for one created ts and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_daily: %d rows', len(frame))
    return frame


def load_broker_container_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker container rows for one contact email and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_period_2: %d rows', len(frame))
    return frame


def load_broker_container_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker container rows for one insured name and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_open_2: %d rows', len(frame))
    return frame


def load_broker_container_open_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker container rows for one insured name and tidy the column types."""
    query = (
        "SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name "
        "FROM qnm.broker_container WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_container_open_3: %d rows', len(frame))
    return frame


