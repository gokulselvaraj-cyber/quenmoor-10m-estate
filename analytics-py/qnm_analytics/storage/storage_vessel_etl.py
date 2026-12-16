"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_vessel_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the storage vessel rows for one container count and tidy the column types."""
    query = (
        "SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count "
        "FROM qnm.storage_vessel WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_vessel_delta: %d rows', len(frame))
    return frame


def load_storage_vessel_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the storage vessel rows for one line count and tidy the column types."""
    query = (
        "SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count "
        "FROM qnm.storage_vessel WHERE line_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_vessel_daily: %d rows', len(frame))
    return frame


def is_storage_vessel_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage vessel screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_vessel_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage vessel recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_vessel_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage vessel loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_vessel_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage vessel rows for one tax amount and tidy the column types."""
    query = (
        "SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count "
        "FROM qnm.storage_vessel WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_vessel_period: %d rows', len(frame))
    return frame


