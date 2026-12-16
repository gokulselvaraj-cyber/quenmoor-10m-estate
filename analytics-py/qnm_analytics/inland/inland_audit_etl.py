"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_audit_period(conn, quantity: int) -> pd.DataFrame:
    """Read the inland audit rows for one quantity and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE quantity = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_period: %d rows', len(frame))
    return frame


def is_inland_audit_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland audit screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_audit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland audit enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_audit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland audit posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_audit_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland audit rows for one tax amount and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_delta: %d rows', len(frame))
    return frame


def is_inland_audit_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland audit posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_audit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland audit enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_audit_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the inland audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_period_2: %d rows', len(frame))
    return frame


def load_inland_audit_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland audit rows for one gross amount and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_delta_2: %d rows', len(frame))
    return frame


def load_inland_audit_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland audit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_daily: %d rows', len(frame))
    return frame


def load_inland_audit_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland audit rows for one created ts and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_delta_3: %d rows', len(frame))
    return frame


def is_inland_audit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland audit reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_audit_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the inland audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity "
        "FROM qnm.inland_audit WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_audit_daily_2: %d rows', len(frame))
    return frame


