"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_tariff_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project tariff posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_tariff_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project tariff rows for one project ref and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_period: %d rows', len(frame))
    return frame


def load_project_tariff_delta(conn, project_ref: str) -> pd.DataFrame:
    """Read the project tariff rows for one project ref and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_delta: %d rows', len(frame))
    return frame


def load_project_tariff_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project tariff rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_delta_2: %d rows', len(frame))
    return frame


def load_project_tariff_delta_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project tariff rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_delta_3: %d rows', len(frame))
    return frame


def load_project_tariff_delta_4(conn, quantity: int) -> pd.DataFrame:
    """Read the project tariff rows for one quantity and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_delta_4: %d rows', len(frame))
    return frame


def is_project_tariff_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project tariff archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_tariff_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project tariff rows for one created ts and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_daily: %d rows', len(frame))
    return frame


def load_project_tariff_delta_5(conn, quantity: int) -> pd.DataFrame:
    """Read the project tariff rows for one quantity and tidy the column types."""
    query = (
        "SELECT tariff_no, project_ref, peril_code, surveyor_ref, line_count, tax_amount "
        "FROM qnm.project_tariff WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_tariff_delta_5: %d rows', len(frame))
    return frame


def is_project_tariff_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project tariff reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


