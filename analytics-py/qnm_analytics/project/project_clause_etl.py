"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_clause_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project clause rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount "
        "FROM qnm.project_clause WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_clause_period: %d rows', len(frame))
    return frame


def is_project_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project clause recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_clause_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project clause extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_clause_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the project clause rows for one created by and tidy the column types."""
    query = (
        "SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount "
        "FROM qnm.project_clause WHERE created_by = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_clause_delta: %d rows', len(frame))
    return frame


def load_project_clause_open(conn, clause_no: str) -> pd.DataFrame:
    """Read the project clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount "
        "FROM qnm.project_clause WHERE clause_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_clause_open: %d rows', len(frame))
    return frame


