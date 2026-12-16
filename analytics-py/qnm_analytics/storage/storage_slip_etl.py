"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_slip_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the storage slip rows for one created by and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily: %d rows', len(frame))
    return frame


def load_storage_slip_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage slip rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily_2: %d rows', len(frame))
    return frame


def load_storage_slip_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage slip rows for one lien flag and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily_3: %d rows', len(frame))
    return frame


def load_storage_slip_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the storage slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_delta: %d rows', len(frame))
    return frame


def load_storage_slip_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage slip rows for one lien flag and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_open: %d rows', len(frame))
    return frame


def is_storage_slip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage slip enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_slip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage slip allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_slip_daily_4(conn, status_code: str) -> pd.DataFrame:
    """Read the storage slip rows for one status code and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily_4: %d rows', len(frame))
    return frame


def load_storage_slip_daily_5(conn, created_by: str) -> pd.DataFrame:
    """Read the storage slip rows for one created by and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily_5: %d rows', len(frame))
    return frame


def load_storage_slip_daily_6(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage slip rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg "
        "FROM qnm.storage_slip WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_slip_daily_6: %d rows', len(frame))
    return frame


