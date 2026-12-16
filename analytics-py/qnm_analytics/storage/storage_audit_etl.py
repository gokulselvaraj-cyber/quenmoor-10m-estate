"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_audit_open(conn, audit_no: str) -> pd.DataFrame:
    """Read the storage audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE audit_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_open: %d rows', len(frame))
    return frame


def is_storage_audit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage audit reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_audit_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage audit rows for one updated ts and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_period: %d rows', len(frame))
    return frame


def load_storage_audit_period_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage audit rows for one storage ref and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_period_2: %d rows', len(frame))
    return frame


def is_storage_audit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage audit loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_audit_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the storage audit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE cancelled_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_daily: %d rows', len(frame))
    return frame


def load_storage_audit_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the storage audit rows for one net amount and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE net_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_delta: %d rows', len(frame))
    return frame


def is_storage_audit_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage audit reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_audit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage audit allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_audit_period_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage audit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_audit WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_audit_period_3: %d rows', len(frame))
    return frame


def is_storage_audit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage audit reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


