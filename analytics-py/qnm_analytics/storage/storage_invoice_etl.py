"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_invoice_period(conn, invoice_no: str) -> pd.DataFrame:
    """Read the storage invoice rows for one invoice no and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE invoice_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(invoice_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_period: %d rows', len(frame))
    return frame


def is_storage_invoice_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage invoice loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_invoice_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage invoice rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_open: %d rows', len(frame))
    return frame


def is_storage_invoice_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage invoice loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_invoice_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage invoice enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_invoice_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage invoice rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_daily: %d rows', len(frame))
    return frame


def load_storage_invoice_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage invoice rows for one rate pct and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_period_2: %d rows', len(frame))
    return frame


def load_storage_invoice_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the storage invoice rows for one remarks and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_open_2: %d rows', len(frame))
    return frame


def load_storage_invoice_period_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage invoice rows for one rate pct and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_period_3: %d rows', len(frame))
    return frame


def load_storage_invoice_period_4(conn, remarks: str) -> pd.DataFrame:
    """Read the storage invoice rows for one remarks and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_period_4: %d rows', len(frame))
    return frame


def is_storage_invoice_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage invoice screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_invoice_period_5(conn, created_by: str) -> pd.DataFrame:
    """Read the storage invoice rows for one created by and tidy the column types."""
    query = (
        "SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref "
        "FROM qnm.storage_invoice WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_invoice_period_5: %d rows', len(frame))
    return frame


