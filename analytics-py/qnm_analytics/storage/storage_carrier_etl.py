"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_carrier_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_open: %d rows', len(frame))
    return frame


def load_storage_carrier_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the storage carrier rows for one created by and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_daily: %d rows', len(frame))
    return frame


def load_storage_carrier_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_daily_2: %d rows', len(frame))
    return frame


def load_storage_carrier_daily_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_daily_3: %d rows', len(frame))
    return frame


def load_storage_carrier_daily_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_daily_4: %d rows', len(frame))
    return frame


def is_storage_carrier_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage carrier extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_carrier_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_delta: %d rows', len(frame))
    return frame


def is_storage_carrier_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage carrier flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_carrier_delta_2(conn, carrier_no: str) -> pd.DataFrame:
    """Read the storage carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount "
        "FROM qnm.storage_carrier WHERE carrier_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_carrier_delta_2: %d rows', len(frame))
    return frame


