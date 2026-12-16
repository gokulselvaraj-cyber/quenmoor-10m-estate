"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_bordereau_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the project bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_project_bordereau_delta: %d rows', len(frame))
    return frame


def load_project_bordereau_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project bordereau rows for one project ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_bordereau_period: %d rows', len(frame))
    return frame


def load_project_bordereau_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the project bordereau rows for one contact email and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_project_bordereau_delta_2: %d rows', len(frame))
    return frame


def load_project_bordereau_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the project bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_project_bordereau_delta_3: %d rows', len(frame))
    return frame


def load_project_bordereau_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project bordereau rows for one broker ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_project_bordereau_period_2: %d rows', len(frame))
    return frame


def is_project_bordereau_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project bordereau loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_bordereau_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project bordereau rows for one broker ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_project_bordereau_open: %d rows', len(frame))
    return frame


def is_project_bordereau_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project bordereau posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_bordereau_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the project bordereau rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name "
        "FROM qnm.project_bordereau WHERE deductible_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_project_bordereau_daily: %d rows', len(frame))
    return frame


