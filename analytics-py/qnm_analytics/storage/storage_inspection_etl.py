"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_inspection_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage inspection rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_open: %d rows', len(frame))
    return frame


def load_storage_inspection_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage inspection rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_open_2: %d rows', len(frame))
    return frame


def is_storage_inspection_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage inspection approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_inspection_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage inspection rows for one storage ref and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_period: %d rows', len(frame))
    return frame


def is_storage_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage inspection allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_inspection_open_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage inspection rows for one storage ref and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_open_3: %d rows', len(frame))
    return frame


def load_storage_inspection_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the storage inspection rows for one remarks and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_daily: %d rows', len(frame))
    return frame


def load_storage_inspection_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_delta: %d rows', len(frame))
    return frame


def is_storage_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage inspection approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_inspection_delta_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage inspection rows for one storage ref and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_delta_2: %d rows', len(frame))
    return frame


def is_storage_inspection_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage inspection extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_inspection_open_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_open_4: %d rows', len(frame))
    return frame


def load_storage_inspection_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage inspection rows for one vessel name and tidy the column types."""
    query = (
        "SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date "
        "FROM qnm.storage_inspection WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_inspection_daily_2: %d rows', len(frame))
    return frame


def is_storage_inspection_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage inspection extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


