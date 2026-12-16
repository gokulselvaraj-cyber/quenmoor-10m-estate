"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_statement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage statement loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_statement_daily(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage statement rows for one storage ref and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_daily: %d rows', len(frame))
    return frame


def load_storage_statement_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage statement rows for one storage ref and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_period: %d rows', len(frame))
    return frame


def load_storage_statement_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the storage statement rows for one created by and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_period_2: %d rows', len(frame))
    return frame


def load_storage_statement_open(conn, created_by: str) -> pd.DataFrame:
    """Read the storage statement rows for one created by and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_open: %d rows', len(frame))
    return frame


def is_storage_statement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage statement reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_statement_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the storage statement rows for one status code and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_period_3: %d rows', len(frame))
    return frame


def load_storage_statement_period_4(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage statement rows for one storage ref and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_period_4: %d rows', len(frame))
    return frame


def load_storage_statement_open_2(conn, statement_no: str) -> pd.DataFrame:
    """Read the storage statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, storage_ref, updated_ts, settlement_date, sum_insured, vessel_name "
        "FROM qnm.storage_statement WHERE statement_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_statement_open_2: %d rows', len(frame))
    return frame


def is_storage_statement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage statement posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


