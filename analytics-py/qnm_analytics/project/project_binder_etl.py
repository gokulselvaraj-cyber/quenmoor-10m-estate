"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_binder_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project binder rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_period: %d rows', len(frame))
    return frame


def load_project_binder_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project binder rows for one created ts and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_delta: %d rows', len(frame))
    return frame


def load_project_binder_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project binder rows for one created ts and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_open: %d rows', len(frame))
    return frame


def load_project_binder_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_open_2: %d rows', len(frame))
    return frame


def load_project_binder_open_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_open_3: %d rows', len(frame))
    return frame


def is_project_binder_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project binder flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_binder_daily(conn, binder_no: str) -> pd.DataFrame:
    """Read the project binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, project_ref, insured_name, effective_date, vessel_name, voyage_ref "
        "FROM qnm.project_binder WHERE binder_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_binder_daily: %d rows', len(frame))
    return frame


def is_project_binder_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project binder approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


