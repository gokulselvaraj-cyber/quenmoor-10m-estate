"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_surveyor_daily(conn, surveyor_no: str) -> pd.DataFrame:
    """Read the project surveyor rows for one surveyor no and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE surveyor_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_daily: %d rows', len(frame))
    return frame


def load_project_surveyor_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project surveyor rows for one expiry date and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_open: %d rows', len(frame))
    return frame


def load_project_surveyor_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the project surveyor rows for one created by and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE created_by = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_daily_2: %d rows', len(frame))
    return frame


def load_project_surveyor_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project surveyor rows for one expiry date and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_delta: %d rows', len(frame))
    return frame


def load_project_surveyor_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project surveyor rows for one lien flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_period: %d rows', len(frame))
    return frame


def is_project_surveyor_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project surveyor re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_surveyor_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project surveyor extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_surveyor_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project surveyor posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_surveyor_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the project surveyor rows for one insured name and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_period_2: %d rows', len(frame))
    return frame


def is_project_surveyor_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project surveyor validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_surveyor_daily_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project surveyor rows for one expiry date and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_daily_3: %d rows', len(frame))
    return frame


def load_project_surveyor_delta_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the project surveyor rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE reserve_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_project_surveyor_delta_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project surveyor rows for one project ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity "
        "FROM qnm.project_surveyor WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_surveyor_delta_3: %d rows', len(frame))
    return frame


