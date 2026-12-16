"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_reserve_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage reserve re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_reserve_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage reserve reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_reserve_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage reserve rows for one cargo class and tidy the column types."""
    query = (
        "SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured "
        "FROM qnm.storage_reserve WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_reserve_open: %d rows', len(frame))
    return frame


def load_storage_reserve_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage reserve rows for one gross amount and tidy the column types."""
    query = (
        "SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured "
        "FROM qnm.storage_reserve WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_reserve_period: %d rows', len(frame))
    return frame


def load_storage_reserve_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage reserve rows for one gross amount and tidy the column types."""
    query = (
        "SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured "
        "FROM qnm.storage_reserve WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_reserve_period_2: %d rows', len(frame))
    return frame


def is_storage_reserve_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage reserve reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_reserve_daily(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage reserve rows for one storage ref and tidy the column types."""
    query = (
        "SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured "
        "FROM qnm.storage_reserve WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_storage_reserve_daily: %d rows', len(frame))
    return frame


