"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_exclusion_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_open: %d rows', len(frame))
    return frame


def load_storage_exclusion_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage exclusion rows for one tax amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_period: %d rows', len(frame))
    return frame


def load_storage_exclusion_delta(conn, priority: int) -> pd.DataFrame:
    """Read the storage exclusion rows for one priority and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE priority = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_delta: %d rows', len(frame))
    return frame


def load_storage_exclusion_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_period_2: %d rows', len(frame))
    return frame


def load_storage_exclusion_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage exclusion rows for one effective date and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_delta_2: %d rows', len(frame))
    return frame


def is_storage_exclusion_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage exclusion validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_exclusion_period_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage exclusion rows for one approved flag and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_period_3: %d rows', len(frame))
    return frame


def load_storage_exclusion_delta_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage exclusion rows for one storage ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_delta_3: %d rows', len(frame))
    return frame


def load_storage_exclusion_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the storage exclusion rows for one quantity and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_open_2: %d rows', len(frame))
    return frame


def load_storage_exclusion_delta_4(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the storage exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE exclusion_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_delta_4: %d rows', len(frame))
    return frame


def load_storage_exclusion_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct "
        "FROM qnm.storage_exclusion WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_exclusion_daily: %d rows', len(frame))
    return frame


