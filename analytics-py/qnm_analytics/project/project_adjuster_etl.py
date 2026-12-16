"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_adjuster_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the project adjuster rows for one insured name and tidy the column types."""
    query = (
        "SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email "
        "FROM qnm.project_adjuster WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_project_adjuster_daily: %d rows', len(frame))
    return frame


def load_project_adjuster_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email "
        "FROM qnm.project_adjuster WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_project_adjuster_delta: %d rows', len(frame))
    return frame


def load_project_adjuster_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the project adjuster rows for one quantity and tidy the column types."""
    query = (
        "SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email "
        "FROM qnm.project_adjuster WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_project_adjuster_daily_2: %d rows', len(frame))
    return frame


def load_project_adjuster_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the project adjuster rows for one quantity and tidy the column types."""
    query = (
        "SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email "
        "FROM qnm.project_adjuster WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_project_adjuster_delta_2: %d rows', len(frame))
    return frame


def is_project_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project adjuster reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_adjuster_daily_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email "
        "FROM qnm.project_adjuster WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_project_adjuster_daily_3: %d rows', len(frame))
    return frame


