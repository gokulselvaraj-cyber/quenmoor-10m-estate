"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_allocation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project allocation approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_allocation_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project allocation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_daily: %d rows', len(frame))
    return frame


def load_project_allocation_open(conn, allocation_no: str) -> pd.DataFrame:
    """Read the project allocation rows for one allocation no and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE allocation_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(allocation_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_open: %d rows', len(frame))
    return frame


def load_project_allocation_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project allocation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_delta: %d rows', len(frame))
    return frame


def load_project_allocation_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project allocation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_daily_2: %d rows', len(frame))
    return frame


def is_project_allocation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project allocation validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_allocation_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the project allocation rows for one insured name and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_period: %d rows', len(frame))
    return frame


def load_project_allocation_daily_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project allocation rows for one project ref and tidy the column types."""
    query = (
        "SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref "
        "FROM qnm.project_allocation WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_allocation_daily_3: %d rows', len(frame))
    return frame


