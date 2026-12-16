"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_manifest_daily(conn, manifest_no: str) -> pd.DataFrame:
    """Read the project manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE manifest_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_daily: %d rows', len(frame))
    return frame


def load_project_manifest_open(conn, quantity: int) -> pd.DataFrame:
    """Read the project manifest rows for one quantity and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_open: %d rows', len(frame))
    return frame


def load_project_manifest_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project manifest rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_daily_2: %d rows', len(frame))
    return frame


def is_project_manifest_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_manifest_open_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project manifest rows for one project ref and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_open_2: %d rows', len(frame))
    return frame


def load_project_manifest_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project manifest rows for one tax amount and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_period: %d rows', len(frame))
    return frame


def load_project_manifest_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the project manifest rows for one line count and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_open_3: %d rows', len(frame))
    return frame


def load_project_manifest_daily_3(conn, country_code: str) -> pd.DataFrame:
    """Read the project manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_daily_3: %d rows', len(frame))
    return frame


def load_project_manifest_daily_4(conn, country_code: str) -> pd.DataFrame:
    """Read the project manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_daily_4: %d rows', len(frame))
    return frame


def load_project_manifest_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project manifest rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_delta: %d rows', len(frame))
    return frame


def load_project_manifest_daily_5(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project manifest rows for one tax amount and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_daily_5: %d rows', len(frame))
    return frame


def load_project_manifest_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project manifest rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT manifest_no, project_ref, insured_name, surveyor_ref, tax_amount, voyage_ref "
        "FROM qnm.project_manifest WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_manifest_period_2: %d rows', len(frame))
    return frame


