"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_deductible_open(conn, created_by: str) -> pd.DataFrame:
    """Read the project deductible rows for one created by and tidy the column types."""
    query = (
        "SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct "
        "FROM qnm.project_deductible WHERE created_by = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_deductible_open: %d rows', len(frame))
    return frame


def is_project_deductible_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_deductible_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project deductible rows for one port of loading and tidy the column types."""
    query = (
        "SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct "
        "FROM qnm.project_deductible WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_deductible_daily: %d rows', len(frame))
    return frame


def load_project_deductible_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project deductible rows for one gross amount and tidy the column types."""
    query = (
        "SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct "
        "FROM qnm.project_deductible WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_deductible_delta: %d rows', len(frame))
    return frame


def is_project_deductible_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


