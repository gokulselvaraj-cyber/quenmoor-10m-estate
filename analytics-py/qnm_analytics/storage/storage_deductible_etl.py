"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_deductible_delta(conn, deductible_no: str) -> pd.DataFrame:
    """Read the storage deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE deductible_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_delta: %d rows', len(frame))
    return frame


def load_storage_deductible_open(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage deductible rows for one storage ref and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_open: %d rows', len(frame))
    return frame


def load_storage_deductible_delta_2(conn, deductible_no: str) -> pd.DataFrame:
    """Read the storage deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE deductible_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_delta_2: %d rows', len(frame))
    return frame


def is_storage_deductible_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage deductible screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_deductible_period(conn, line_count: int) -> pd.DataFrame:
    """Read the storage deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE line_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_period: %d rows', len(frame))
    return frame


def load_storage_deductible_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage deductible rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_open_2: %d rows', len(frame))
    return frame


def is_storage_deductible_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage deductible reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_deductible_delta_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage deductible rows for one cargo class and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_delta_3: %d rows', len(frame))
    return frame


def load_storage_deductible_open_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage deductible rows for one storage ref and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_open_3: %d rows', len(frame))
    return frame


def load_storage_deductible_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage deductible rows for one lien flag and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_period_2: %d rows', len(frame))
    return frame


def is_storage_deductible_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage deductible allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_deductible_open_4(conn, deductible_no: str) -> pd.DataFrame:
    """Read the storage deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE deductible_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_open_4: %d rows', len(frame))
    return frame


def load_storage_deductible_delta_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage deductible rows for one updated ts and tidy the column types."""
    query = (
        "SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount "
        "FROM qnm.storage_deductible WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_deductible_delta_4: %d rows', len(frame))
    return frame


