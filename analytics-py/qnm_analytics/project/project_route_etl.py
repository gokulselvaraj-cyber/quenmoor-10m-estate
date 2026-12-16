"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_route_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the project route rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks "
        "FROM qnm.project_route WHERE deductible_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_route_open: %d rows', len(frame))
    return frame


def load_project_route_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project route rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks "
        "FROM qnm.project_route WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_route_delta: %d rows', len(frame))
    return frame


def load_project_route_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project route rows for one port of loading and tidy the column types."""
    query = (
        "SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks "
        "FROM qnm.project_route WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_route_open_2: %d rows', len(frame))
    return frame


def is_project_route_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project route archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_route_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project route rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks "
        "FROM qnm.project_route WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_route_daily: %d rows', len(frame))
    return frame


