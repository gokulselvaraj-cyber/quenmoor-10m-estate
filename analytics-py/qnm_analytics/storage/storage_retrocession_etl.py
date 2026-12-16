"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage retrocession reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_retrocession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage retrocession screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_retrocession_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage retrocession rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts "
        "FROM qnm.storage_retrocession WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_retrocession_daily: %d rows', len(frame))
    return frame


def is_storage_retrocession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage retrocession extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_retrocession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage retrocession reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_retrocession_daily_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage retrocession rows for one storage ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts "
        "FROM qnm.storage_retrocession WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_retrocession_daily_2: %d rows', len(frame))
    return frame


def is_storage_retrocession_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage retrocession screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_retrocession_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage retrocession screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_retrocession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage retrocession allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_retrocession_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage retrocession reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_retrocession_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts "
        "FROM qnm.storage_retrocession WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_retrocession_delta: %d rows', len(frame))
    return frame


def load_storage_retrocession_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage retrocession rows for one vessel name and tidy the column types."""
    query = (
        "SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts "
        "FROM qnm.storage_retrocession WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_retrocession_period: %d rows', len(frame))
    return frame


