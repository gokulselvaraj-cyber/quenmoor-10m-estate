"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_clause_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland clause allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_clause_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland clause rows for one approved flag and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_delta: %d rows', len(frame))
    return frame


def load_inland_clause_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland clause rows for one tax amount and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_period: %d rows', len(frame))
    return frame


def is_inland_clause_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland clause allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_clause_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland clause rows for one updated ts and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_open: %d rows', len(frame))
    return frame


def load_inland_clause_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland clause rows for one effective date and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_period_2: %d rows', len(frame))
    return frame


def load_inland_clause_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland clause rows for one effective date and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_open_2: %d rows', len(frame))
    return frame


def is_inland_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland clause reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_clause_open_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland clause rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_open_3: %d rows', len(frame))
    return frame


def load_inland_clause_delta_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland clause rows for one updated ts and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_delta_2: %d rows', len(frame))
    return frame


def load_inland_clause_delta_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland clause rows for one inland ref and tidy the column types."""
    query = (
        "SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount "
        "FROM qnm.inland_clause WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_clause_delta_3: %d rows', len(frame))
    return frame


