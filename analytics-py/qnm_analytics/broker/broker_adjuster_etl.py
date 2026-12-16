"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_adjuster_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount "
        "FROM qnm.broker_adjuster WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_adjuster_open: %d rows', len(frame))
    return frame


def load_broker_adjuster_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount "
        "FROM qnm.broker_adjuster WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_adjuster_period: %d rows', len(frame))
    return frame


def is_broker_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker adjuster archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_adjuster_open_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker adjuster rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount "
        "FROM qnm.broker_adjuster WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_adjuster_open_2: %d rows', len(frame))
    return frame


def load_broker_adjuster_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount "
        "FROM qnm.broker_adjuster WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_adjuster_daily: %d rows', len(frame))
    return frame


def load_broker_adjuster_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker adjuster rows for one broker ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount "
        "FROM qnm.broker_adjuster WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_adjuster_period_2: %d rows', len(frame))
    return frame


