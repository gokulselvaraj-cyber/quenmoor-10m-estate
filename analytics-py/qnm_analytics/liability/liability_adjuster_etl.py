"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_adjuster_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one created by and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_liability_adjuster_daily: %d rows', len(frame))
    return frame


def load_liability_adjuster_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the liability adjuster rows for one line count and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_liability_adjuster_daily_2: %d rows', len(frame))
    return frame


def is_liability_adjuster_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability adjuster reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_adjuster_open(conn, line_count: int) -> pd.DataFrame:
    """Read the liability adjuster rows for one line count and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_liability_adjuster_open: %d rows', len(frame))
    return frame


def load_liability_adjuster_period(conn, created_by: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one created by and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_liability_adjuster_period: %d rows', len(frame))
    return frame


def load_liability_adjuster_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one remarks and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_adjuster_delta: %d rows', len(frame))
    return frame


def is_liability_adjuster_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_adjuster_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one remarks and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_adjuster_open_2: %d rows', len(frame))
    return frame


def load_liability_adjuster_daily_3(conn, remarks: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one remarks and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_liability_adjuster_daily_3: %d rows', len(frame))
    return frame


def load_liability_adjuster_daily_4(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability adjuster rows for one liability ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, liability_ref, voyage_ref, lien_flag, line_count, created_by "
        "FROM qnm.liability_adjuster WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_adjuster_daily_4: %d rows', len(frame))
    return frame


def is_liability_adjuster_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


