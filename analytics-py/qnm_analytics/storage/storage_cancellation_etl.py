"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage cancellation validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage cancellation validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_cancellation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage cancellation flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_cancellation_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage cancellation rows for one vessel name and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_period: %d rows', len(frame))
    return frame


def load_storage_cancellation_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_daily: %d rows', len(frame))
    return frame


def load_storage_cancellation_daily_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the storage cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE cancellation_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_daily_2: %d rows', len(frame))
    return frame


def load_storage_cancellation_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage cancellation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_daily_3: %d rows', len(frame))
    return frame


def is_storage_cancellation_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage cancellation extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_cancellation_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the storage cancellation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE gross_weight_kg = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_open: %d rows', len(frame))
    return frame


def is_storage_cancellation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage cancellation allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_cancellation_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage cancellation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code "
        "FROM qnm.storage_cancellation WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_cancellation_delta: %d rows', len(frame))
    return frame


