"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_ledger_period(conn, remarks: str) -> pd.DataFrame:
    """Read the project ledger rows for one remarks and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_period: %d rows', len(frame))
    return frame


def load_project_ledger_open(conn, priority: int) -> pd.DataFrame:
    """Read the project ledger rows for one priority and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_open: %d rows', len(frame))
    return frame


def is_project_ledger_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project ledger allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_ledger_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project ledger rows for one cargo class and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_delta: %d rows', len(frame))
    return frame


def load_project_ledger_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project ledger rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_daily: %d rows', len(frame))
    return frame


def load_project_ledger_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project ledger rows for one gross amount and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_period_2: %d rows', len(frame))
    return frame


def load_project_ledger_period_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project ledger rows for one project ref and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_period_3: %d rows', len(frame))
    return frame


def load_project_ledger_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project ledger rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count "
        "FROM qnm.project_ledger WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_ledger_open_2: %d rows', len(frame))
    return frame


def is_project_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project ledger approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project ledger reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


