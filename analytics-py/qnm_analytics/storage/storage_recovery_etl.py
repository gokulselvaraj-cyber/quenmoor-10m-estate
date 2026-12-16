"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_recovery_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage recovery rows for one insured name and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_period: %d rows', len(frame))
    return frame


def load_storage_recovery_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the storage recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_daily: %d rows', len(frame))
    return frame


def is_storage_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage recovery extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_recovery_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the storage recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_daily_2: %d rows', len(frame))
    return frame


def load_storage_recovery_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_open: %d rows', len(frame))
    return frame


def load_storage_recovery_daily_3(conn, recovery_no: str) -> pd.DataFrame:
    """Read the storage recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE recovery_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_daily_3: %d rows', len(frame))
    return frame


def load_storage_recovery_open_2(conn, created_by: str) -> pd.DataFrame:
    """Read the storage recovery rows for one created by and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_open_2: %d rows', len(frame))
    return frame


def load_storage_recovery_daily_4(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_daily_4: %d rows', len(frame))
    return frame


def is_storage_recovery_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage recovery flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_recovery_period_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage recovery rows for one storage ref and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_period_2: %d rows', len(frame))
    return frame


def load_storage_recovery_period_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage recovery rows for one gross amount and tidy the column types."""
    query = (
        "SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge "
        "FROM qnm.storage_recovery WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_storage_recovery_period_3: %d rows', len(frame))
    return frame


