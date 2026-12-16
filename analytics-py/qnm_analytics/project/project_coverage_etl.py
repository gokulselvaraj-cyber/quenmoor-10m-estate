"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_coverage_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project coverage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts "
        "FROM qnm.project_coverage WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_coverage_open: %d rows', len(frame))
    return frame


def is_project_coverage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project coverage extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_coverage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project coverage extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_coverage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project coverage recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_coverage_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project coverage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts "
        "FROM qnm.project_coverage WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_coverage_open_2: %d rows', len(frame))
    return frame


