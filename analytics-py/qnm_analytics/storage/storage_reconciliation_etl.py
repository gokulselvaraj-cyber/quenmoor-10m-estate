"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_reconciliation_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the storage reconciliation rows for one country code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_daily: %d rows', len(frame))
    return frame


def load_storage_reconciliation_open(conn, priority: int) -> pd.DataFrame:
    """Read the storage reconciliation rows for one priority and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE priority = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_open: %d rows', len(frame))
    return frame


def load_storage_reconciliation_period(conn, created_by: str) -> pd.DataFrame:
    """Read the storage reconciliation rows for one created by and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_period: %d rows', len(frame))
    return frame


def load_storage_reconciliation_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage reconciliation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_storage_reconciliation_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the storage reconciliation rows for one priority and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE priority = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_daily_2: %d rows', len(frame))
    return frame


def load_storage_reconciliation_open_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage reconciliation rows for one storage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, storage_ref, country_code, quantity, gross_amount, effective_date "
        "FROM qnm.storage_reconciliation WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_storage_reconciliation_open_2: %d rows', len(frame))
    return frame


