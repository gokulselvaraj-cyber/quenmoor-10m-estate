"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_renewal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project renewal reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_renewal_daily(conn, renewal_no: str) -> pd.DataFrame:
    """Read the project renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE renewal_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_daily: %d rows', len(frame))
    return frame


def is_project_renewal_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project renewal loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_renewal_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project renewal rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_daily_2: %d rows', len(frame))
    return frame


def is_project_renewal_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project renewal flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_renewal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project renewal allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_renewal_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project renewal posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_renewal_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the project renewal rows for one container count and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_delta: %d rows', len(frame))
    return frame


def is_project_renewal_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project renewal validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_renewal_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the project renewal rows for one contact email and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_delta_2: %d rows', len(frame))
    return frame


def is_project_renewal_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project renewal re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_renewal_daily_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project renewal rows for one project ref and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_daily_3: %d rows', len(frame))
    return frame


def is_project_renewal_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project renewal screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_renewal_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project renewal rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_period: %d rows', len(frame))
    return frame


def is_project_renewal_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project renewal validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_renewal_daily_4(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the project renewal rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT renewal_no, project_ref, approved_flag, gross_weight_kg, container_count, status_code "
        "FROM qnm.project_renewal WHERE reserve_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_renewal_daily_4: %d rows', len(frame))
    return frame


