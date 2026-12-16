"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_journal_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage journal extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_journal_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage journal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag "
        "FROM qnm.storage_journal WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_journal_period: %d rows', len(frame))
    return frame


def load_storage_journal_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the storage journal rows for one status code and tidy the column types."""
    query = (
        "SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag "
        "FROM qnm.storage_journal WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_journal_delta: %d rows', len(frame))
    return frame


def is_storage_journal_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage journal allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_journal_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage journal rows for one approved flag and tidy the column types."""
    query = (
        "SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag "
        "FROM qnm.storage_journal WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_journal_delta_2: %d rows', len(frame))
    return frame


def load_storage_journal_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage journal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag "
        "FROM qnm.storage_journal WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_journal_delta_3: %d rows', len(frame))
    return frame


