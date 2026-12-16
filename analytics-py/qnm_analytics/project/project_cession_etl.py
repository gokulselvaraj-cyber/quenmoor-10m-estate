"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_cession_delta(conn, priority: int) -> pd.DataFrame:
    """Read the project cession rows for one priority and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_delta: %d rows', len(frame))
    return frame


def load_project_cession_daily(conn, cession_no: str) -> pd.DataFrame:
    """Read the project cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE cession_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_daily: %d rows', len(frame))
    return frame


def is_project_cession_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project cession flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_cession_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project cession rows for one net amount and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_daily_2: %d rows', len(frame))
    return frame


def load_project_cession_daily_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project cession rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_daily_3: %d rows', len(frame))
    return frame


def load_project_cession_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project cession rows for one project ref and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_open: %d rows', len(frame))
    return frame


def load_project_cession_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project cession rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date "
        "FROM qnm.project_cession WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_cession_delta_2: %d rows', len(frame))
    return frame


def is_project_cession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project cession validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


