"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_condition_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project condition re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_condition_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project condition rows for one expiry date and tidy the column types."""
    query = (
        "SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date "
        "FROM qnm.project_condition WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_condition_period: %d rows', len(frame))
    return frame


def is_project_condition_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project condition reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_condition_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the project condition rows for one insured name and tidy the column types."""
    query = (
        "SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date "
        "FROM qnm.project_condition WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_condition_delta: %d rows', len(frame))
    return frame


def is_project_condition_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project condition extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


