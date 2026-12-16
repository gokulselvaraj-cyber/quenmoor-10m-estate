"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_ledger_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage ledger rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref "
        "FROM qnm.storage_ledger WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_ledger_delta: %d rows', len(frame))
    return frame


def load_storage_ledger_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage ledger rows for one broker ref and tidy the column types."""
    query = (
        "SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref "
        "FROM qnm.storage_ledger WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_ledger_delta_2: %d rows', len(frame))
    return frame


def is_storage_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage ledger screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_ledger_period(conn, ledger_no: str) -> pd.DataFrame:
    """Read the storage ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref "
        "FROM qnm.storage_ledger WHERE ledger_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_ledger_period: %d rows', len(frame))
    return frame


