"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_exposure_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project exposure rows for one net amount and tidy the column types."""
    query = (
        "SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code "
        "FROM qnm.project_exposure WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_exposure_open: %d rows', len(frame))
    return frame


def load_project_exposure_daily(conn, project_ref: str) -> pd.DataFrame:
    """Read the project exposure rows for one project ref and tidy the column types."""
    query = (
        "SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code "
        "FROM qnm.project_exposure WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_exposure_daily: %d rows', len(frame))
    return frame


def load_project_exposure_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the project exposure rows for one updated ts and tidy the column types."""
    query = (
        "SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code "
        "FROM qnm.project_exposure WHERE updated_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_exposure_delta: %d rows', len(frame))
    return frame


def is_project_exposure_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exposure re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_exposure_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project exposure rows for one project ref and tidy the column types."""
    query = (
        "SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code "
        "FROM qnm.project_exposure WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_exposure_period: %d rows', len(frame))
    return frame


def load_project_exposure_open_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project exposure rows for one project ref and tidy the column types."""
    query = (
        "SELECT exposure_no, project_ref, gross_weight_kg, currency_code, broker_ref, status_code "
        "FROM qnm.project_exposure WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_exposure_open_2: %d rows', len(frame))
    return frame


def is_project_exposure_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exposure screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_exposure_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exposure archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


