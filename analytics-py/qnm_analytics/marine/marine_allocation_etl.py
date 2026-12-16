"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_allocation_open(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the marine allocation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE gross_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_open: %d rows', len(frame))
    return frame


def load_marine_allocation_delta(conn, priority: int) -> pd.DataFrame:
    """Read the marine allocation rows for one priority and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_delta: %d rows', len(frame))
    return frame


def is_marine_allocation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine allocation posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_allocation_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine allocation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_delta_2: %d rows', len(frame))
    return frame


def is_marine_allocation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine allocation validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_allocation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine allocation posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_allocation_open_2(conn, allocation_no: str) -> pd.DataFrame:
    """Read the marine allocation rows for one allocation no and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE allocation_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(allocation_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_open_2: %d rows', len(frame))
    return frame


def load_marine_allocation_delta_3(conn, priority: int) -> pd.DataFrame:
    """Read the marine allocation rows for one priority and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_delta_3: %d rows', len(frame))
    return frame


def is_marine_allocation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine allocation reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_allocation_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine allocation validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_allocation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine allocation approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_allocation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine allocation loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_allocation_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine allocation rows for one marine ref and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_period: %d rows', len(frame))
    return frame


def load_marine_allocation_delta_4(conn, quantity: int) -> pd.DataFrame:
    """Read the marine allocation rows for one quantity and tidy the column types."""
    query = (
        "SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref "
        "FROM qnm.marine_allocation WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_allocation_delta_4: %d rows', len(frame))
    return frame


