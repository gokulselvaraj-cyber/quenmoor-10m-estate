"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_policy_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the inland policy rows for one cargo class and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE cargo_class = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_inland_policy_delta: %d rows', len(frame))
    return frame


def is_inland_policy_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland policy allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_policy_period(conn, created_by: str) -> pd.DataFrame:
    """Read the inland policy rows for one created by and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_inland_policy_period: %d rows', len(frame))
    return frame


def is_inland_policy_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland policy enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_policy_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland policy recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_policy_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the inland policy rows for one created by and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_inland_policy_period_2: %d rows', len(frame))
    return frame


def load_inland_policy_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the inland policy rows for one created by and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_inland_policy_daily: %d rows', len(frame))
    return frame


def load_inland_policy_period_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland policy rows for one peril code and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_inland_policy_period_3: %d rows', len(frame))
    return frame


def load_inland_policy_delta_2(conn, policy_no: str) -> pd.DataFrame:
    """Read the inland policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE policy_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    log.info('load_inland_policy_delta_2: %d rows', len(frame))
    return frame


def load_inland_policy_delta_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the inland policy rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE treaty_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_inland_policy_delta_3: %d rows', len(frame))
    return frame


def load_inland_policy_delta_4(conn, policy_no: str) -> pd.DataFrame:
    """Read the inland policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref "
        "FROM qnm.inland_policy WHERE policy_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    log.info('load_inland_policy_delta_4: %d rows', len(frame))
    return frame


