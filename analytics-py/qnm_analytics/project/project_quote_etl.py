"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_quote_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project quote loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_quote_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project quote rows for one cargo class and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_delta: %d rows', len(frame))
    return frame


def load_project_quote_daily(conn, project_ref: str) -> pd.DataFrame:
    """Read the project quote rows for one project ref and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_daily: %d rows', len(frame))
    return frame


def load_project_quote_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the project quote rows for one remarks and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_delta_2: %d rows', len(frame))
    return frame


def is_project_quote_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project quote loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_quote_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project quote allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_quote_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the project quote rows for one sum insured and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE sum_insured = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_period: %d rows', len(frame))
    return frame


def load_project_quote_open(conn, remarks: str) -> pd.DataFrame:
    """Read the project quote rows for one remarks and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_open: %d rows', len(frame))
    return frame


def load_project_quote_daily_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project quote rows for one project ref and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_daily_2: %d rows', len(frame))
    return frame


def load_project_quote_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the project quote rows for one currency code and tidy the column types."""
    query = (
        "SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by "
        "FROM qnm.project_quote WHERE currency_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_quote_period_2: %d rows', len(frame))
    return frame


def is_project_quote_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project quote loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


