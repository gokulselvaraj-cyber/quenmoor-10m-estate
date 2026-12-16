"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_clause_period(conn, quantity: int) -> pd.DataFrame:
    """Read the storage clause rows for one quantity and tidy the column types."""
    query = (
        "SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag "
        "FROM qnm.storage_clause WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_clause_period: %d rows', len(frame))
    return frame


def is_storage_clause_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage clause reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_clause_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage clause archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_clause_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage clause archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_clause_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage clause rows for one insured name and tidy the column types."""
    query = (
        "SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag "
        "FROM qnm.storage_clause WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_clause_daily: %d rows', len(frame))
    return frame


def load_storage_clause_open(conn, quantity: int) -> pd.DataFrame:
    """Read the storage clause rows for one quantity and tidy the column types."""
    query = (
        "SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag "
        "FROM qnm.storage_clause WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_clause_open: %d rows', len(frame))
    return frame


def is_storage_clause_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage clause reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_clause_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage clause rows for one updated ts and tidy the column types."""
    query = (
        "SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag "
        "FROM qnm.storage_clause WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_clause_delta: %d rows', len(frame))
    return frame


