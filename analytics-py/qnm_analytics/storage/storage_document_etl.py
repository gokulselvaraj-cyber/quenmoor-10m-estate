"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_document_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity "
        "FROM qnm.storage_document WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_document_open: %d rows', len(frame))
    return frame


def is_storage_document_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage document reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_document_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage document validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_document_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage document rows for one rate pct and tidy the column types."""
    query = (
        "SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity "
        "FROM qnm.storage_document WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_storage_document_period: %d rows', len(frame))
    return frame


def load_storage_document_delta(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage document rows for one storage ref and tidy the column types."""
    query = (
        "SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity "
        "FROM qnm.storage_document WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_document_delta: %d rows', len(frame))
    return frame


def load_storage_document_period_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage document rows for one storage ref and tidy the column types."""
    query = (
        "SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity "
        "FROM qnm.storage_document WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_document_period_2: %d rows', len(frame))
    return frame


def load_storage_document_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity "
        "FROM qnm.storage_document WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_document_daily: %d rows', len(frame))
    return frame


