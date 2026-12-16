"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_currency_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability currency rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_daily: %d rows', len(frame))
    return frame


def load_liability_currency_period(conn, currency_no: str) -> pd.DataFrame:
    """Read the liability currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE currency_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_period: %d rows', len(frame))
    return frame


def is_liability_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_currency_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability currency rows for one contact email and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_delta: %d rows', len(frame))
    return frame


def is_liability_currency_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability currency approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_currency_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability currency rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_delta_2: %d rows', len(frame))
    return frame


def load_liability_currency_open(conn, created_by: str) -> pd.DataFrame:
    """Read the liability currency rows for one created by and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_open: %d rows', len(frame))
    return frame


def load_liability_currency_daily_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the liability currency rows for one gross amount and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE gross_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_daily_2: %d rows', len(frame))
    return frame


def is_liability_currency_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability currency screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_currency_daily_3(conn, status_code: str) -> pd.DataFrame:
    """Read the liability currency rows for one status code and tidy the column types."""
    query = (
        "SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code "
        "FROM qnm.liability_currency WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_currency_daily_3: %d rows', len(frame))
    return frame


def is_liability_currency_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_currency_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability currency recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_currency_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability currency re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


