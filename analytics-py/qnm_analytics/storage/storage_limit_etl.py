"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_limit_period(conn, limit_no: str) -> pd.DataFrame:
    """Read the storage limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE limit_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_period: %d rows', len(frame))
    return frame


def is_storage_limit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_limit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage limit reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_limit_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage limit rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_daily: %d rows', len(frame))
    return frame


def load_storage_limit_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the storage limit rows for one peril code and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE peril_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_period_2: %d rows', len(frame))
    return frame


def load_storage_limit_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the storage limit rows for one peril code and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE peril_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_delta: %d rows', len(frame))
    return frame


def load_storage_limit_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage limit rows for one contact email and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_period_3: %d rows', len(frame))
    return frame


def load_storage_limit_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage limit rows for one currency code and tidy the column types."""
    query = (
        "SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag "
        "FROM qnm.storage_limit WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_limit_open: %d rows', len(frame))
    return frame


def is_storage_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage limit reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


