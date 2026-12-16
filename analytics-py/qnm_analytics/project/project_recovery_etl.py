"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_recovery_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project recovery rows for one lien flag and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_daily: %d rows', len(frame))
    return frame


def load_project_recovery_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the project recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_delta: %d rows', len(frame))
    return frame


def is_project_recovery_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project recovery approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_recovery_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project recovery recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_recovery_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project recovery recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_recovery_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project recovery reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_recovery_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the project recovery rows for one container count and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_daily_2: %d rows', len(frame))
    return frame


def load_project_recovery_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project recovery rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_open: %d rows', len(frame))
    return frame


def load_project_recovery_daily_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project recovery rows for one cargo class and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_daily_3: %d rows', len(frame))
    return frame


def load_project_recovery_daily_4(conn, recovery_no: str) -> pd.DataFrame:
    """Read the project recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount "
        "FROM qnm.project_recovery WHERE recovery_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_recovery_daily_4: %d rows', len(frame))
    return frame


def is_project_recovery_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project recovery allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


