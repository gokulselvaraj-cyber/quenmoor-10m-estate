"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_incident_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_incident_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage incident rows for one tax amount and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_period: %d rows', len(frame))
    return frame


def is_storage_incident_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_incident_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage incident rows for one created ts and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_open: %d rows', len(frame))
    return frame


def is_storage_incident_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_incident_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage incident rows for one rate pct and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_daily: %d rows', len(frame))
    return frame


def load_storage_incident_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the storage incident rows for one created by and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_open_2: %d rows', len(frame))
    return frame


def load_storage_incident_open_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage incident rows for one created ts and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_open_3: %d rows', len(frame))
    return frame


def load_storage_incident_open_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage incident rows for one tax amount and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_open_4: %d rows', len(frame))
    return frame


def is_storage_incident_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_incident_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage incident rows for one approved flag and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_daily_2: %d rows', len(frame))
    return frame


def is_storage_incident_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_incident_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the storage incident rows for one peril code and tidy the column types."""
    query = (
        "SELECT incident_no, storage_ref, insured_name, tax_amount, approved_flag, created_by "
        "FROM qnm.storage_incident WHERE peril_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_incident_delta: %d rows', len(frame))
    return frame


