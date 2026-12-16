"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland settlement loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_settlement_delta(conn, priority: int) -> pd.DataFrame:
    """Read the inland settlement rows for one priority and tidy the column types."""
    query = (
        "SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by "
        "FROM qnm.inland_settlement WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_settlement_delta: %d rows', len(frame))
    return frame


def is_inland_settlement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland settlement reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_settlement_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland settlement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by "
        "FROM qnm.inland_settlement WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_settlement_period: %d rows', len(frame))
    return frame


def is_inland_settlement_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland settlement allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_settlement_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the inland settlement rows for one created by and tidy the column types."""
    query = (
        "SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by "
        "FROM qnm.inland_settlement WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_settlement_period_2: %d rows', len(frame))
    return frame


def load_inland_settlement_open(conn, created_by: str) -> pd.DataFrame:
    """Read the inland settlement rows for one created by and tidy the column types."""
    query = (
        "SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by "
        "FROM qnm.inland_settlement WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_settlement_open: %d rows', len(frame))
    return frame


def is_inland_settlement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland settlement reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_settlement_period_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland settlement rows for one inland ref and tidy the column types."""
    query = (
        "SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by "
        "FROM qnm.inland_settlement WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_settlement_period_3: %d rows', len(frame))
    return frame


def is_inland_settlement_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland settlement archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


