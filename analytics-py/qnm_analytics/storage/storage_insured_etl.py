"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_insured_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_insured_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_open: %d rows', len(frame))
    return frame


def is_storage_insured_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_insured_period(conn, insured_no: str) -> pd.DataFrame:
    """Read the storage insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE insured_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_period: %d rows', len(frame))
    return frame


def is_storage_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_insured_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_open_2: %d rows', len(frame))
    return frame


def load_storage_insured_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_daily: %d rows', len(frame))
    return frame


def load_storage_insured_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the storage insured rows for one container count and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_period_2: %d rows', len(frame))
    return frame


def load_storage_insured_open_3(conn, country_code: str) -> pd.DataFrame:
    """Read the storage insured rows for one country code and tidy the column types."""
    query = (
        "SELECT insured_no, storage_ref, remarks, container_count, updated_ts, quantity "
        "FROM qnm.storage_insured WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_insured_open_3: %d rows', len(frame))
    return frame


def is_storage_insured_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


