"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_accumulation_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project accumulation rows for one port of loading and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_delta: %d rows', len(frame))
    return frame


def load_project_accumulation_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project accumulation rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_period: %d rows', len(frame))
    return frame


def load_project_accumulation_open(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the project accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE accumulation_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_open: %d rows', len(frame))
    return frame


def load_project_accumulation_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the project accumulation rows for one priority and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_delta_2: %d rows', len(frame))
    return frame


def is_project_accumulation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project accumulation allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_accumulation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project accumulation reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project accumulation screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_accumulation_period_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project accumulation rows for one project ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_period_2: %d rows', len(frame))
    return frame


def is_project_accumulation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project accumulation enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_accumulation_period_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project accumulation rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_period_3: %d rows', len(frame))
    return frame


def load_project_accumulation_open_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project accumulation rows for one project ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_open_2: %d rows', len(frame))
    return frame


def load_project_accumulation_daily(conn, priority: int) -> pd.DataFrame:
    """Read the project accumulation rows for one priority and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_daily: %d rows', len(frame))
    return frame


def load_project_accumulation_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the project accumulation rows for one country code and tidy the column types."""
    query = (
        "SELECT accumulation_no, project_ref, gross_amount, priority, treaty_ref, port_of_loading "
        "FROM qnm.project_accumulation WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_accumulation_daily_2: %d rows', len(frame))
    return frame


