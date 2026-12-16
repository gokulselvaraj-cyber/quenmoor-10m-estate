"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_allocation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage allocation recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_allocation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage allocation validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_allocation_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage allocation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount "
        "FROM qnm.storage_allocation WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_allocation_period: %d rows', len(frame))
    return frame


def is_storage_allocation_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage allocation approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_allocation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage allocation extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_allocation_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the storage allocation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount "
        "FROM qnm.storage_allocation WHERE expiry_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_allocation_delta: %d rows', len(frame))
    return frame


def is_storage_allocation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage allocation screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_allocation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage allocation allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_allocation_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage allocation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount "
        "FROM qnm.storage_allocation WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_allocation_daily: %d rows', len(frame))
    return frame


def load_storage_allocation_delta_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage allocation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount "
        "FROM qnm.storage_allocation WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_allocation_delta_2: %d rows', len(frame))
    return frame


