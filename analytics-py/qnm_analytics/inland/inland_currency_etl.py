"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_currency_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland currency rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email "
        "FROM qnm.inland_currency WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_currency_period: %d rows', len(frame))
    return frame


def load_inland_currency_delta(conn, currency_no: str) -> pd.DataFrame:
    """Read the inland currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email "
        "FROM qnm.inland_currency WHERE currency_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_currency_delta: %d rows', len(frame))
    return frame


def is_inland_currency_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland currency loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_currency_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland currency enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_currency_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland currency rows for one created ts and tidy the column types."""
    query = (
        "SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email "
        "FROM qnm.inland_currency WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_currency_delta_2: %d rows', len(frame))
    return frame


def is_inland_currency_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland currency approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_currency_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland currency rows for one contact email and tidy the column types."""
    query = (
        "SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email "
        "FROM qnm.inland_currency WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_currency_period_2: %d rows', len(frame))
    return frame


def is_inland_currency_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland currency reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_currency_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland currency screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


