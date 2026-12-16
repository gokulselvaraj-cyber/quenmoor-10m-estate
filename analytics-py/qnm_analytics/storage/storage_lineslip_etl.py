"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_lineslip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage lineslip reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_lineslip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage lineslip flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_lineslip_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage lineslip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count "
        "FROM qnm.storage_lineslip WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_lineslip_daily: %d rows', len(frame))
    return frame


def load_storage_lineslip_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage lineslip rows for one port of loading and tidy the column types."""
    query = (
        "SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count "
        "FROM qnm.storage_lineslip WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_lineslip_period: %d rows', len(frame))
    return frame


def load_storage_lineslip_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage lineslip rows for one port of loading and tidy the column types."""
    query = (
        "SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count "
        "FROM qnm.storage_lineslip WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_lineslip_period_2: %d rows', len(frame))
    return frame


