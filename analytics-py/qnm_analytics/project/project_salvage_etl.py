"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_salvage_open(conn, status_code: str) -> pd.DataFrame:
    """Read the project salvage rows for one status code and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE status_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_open: %d rows', len(frame))
    return frame


def is_project_salvage_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project salvage reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_salvage_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project salvage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_delta: %d rows', len(frame))
    return frame


def load_project_salvage_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the project salvage rows for one contact email and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_open_2: %d rows', len(frame))
    return frame


def load_project_salvage_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project salvage rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_period: %d rows', len(frame))
    return frame


def load_project_salvage_period_2(conn, salvage_no: str) -> pd.DataFrame:
    """Read the project salvage rows for one salvage no and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE salvage_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(salvage_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_period_2: %d rows', len(frame))
    return frame


def load_project_salvage_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the project salvage rows for one contact email and tidy the column types."""
    query = (
        "SELECT salvage_no, project_ref, sum_insured, remarks, approved_flag, settlement_date "
        "FROM qnm.project_salvage WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_salvage_open_3: %d rows', len(frame))
    return frame


def is_project_salvage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project salvage loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


