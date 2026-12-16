"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_reconciliation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reconciliation archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_reconciliation_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project reconciliation rows for one project ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, project_ref, status_code, container_count, deductible_amount, voyage_ref "
        "FROM qnm.project_reconciliation WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_reconciliation_open: %d rows', len(frame))
    return frame


def load_project_reconciliation_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project reconciliation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, project_ref, status_code, container_count, deductible_amount, voyage_ref "
        "FROM qnm.project_reconciliation WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_reconciliation_open_2: %d rows', len(frame))
    return frame


def load_project_reconciliation_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project reconciliation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, project_ref, status_code, container_count, deductible_amount, voyage_ref "
        "FROM qnm.project_reconciliation WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_reconciliation_delta: %d rows', len(frame))
    return frame


