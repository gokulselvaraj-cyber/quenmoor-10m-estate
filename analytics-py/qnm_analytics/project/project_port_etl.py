"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_port_period(conn, remarks: str) -> pd.DataFrame:
    """Read the project port rows for one remarks and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_period: %d rows', len(frame))
    return frame


def is_project_port_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project port reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_port_daily(conn, priority: int) -> pd.DataFrame:
    """Read the project port rows for one priority and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_daily: %d rows', len(frame))
    return frame


def load_project_port_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the project port rows for one priority and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_period_2: %d rows', len(frame))
    return frame


def is_project_port_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project port loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_port_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the project port rows for one effective date and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_delta: %d rows', len(frame))
    return frame


def is_project_port_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project port archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_port_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project port flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_port_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project port posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_port_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project port rows for one port of loading and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_delta_2: %d rows', len(frame))
    return frame


def load_project_port_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project port rows for one project ref and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_open: %d rows', len(frame))
    return frame


def load_project_port_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project port rows for one port of loading and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_daily_2: %d rows', len(frame))
    return frame


def is_project_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project port reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_port_open_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project port rows for one project ref and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_open_2: %d rows', len(frame))
    return frame


def load_project_port_period_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project port rows for one settlement date and tidy the column types."""
    query = (
        "SELECT port_no, project_ref, priority, broker_ref, effective_date, quantity "
        "FROM qnm.project_port WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_port_period_3: %d rows', len(frame))
    return frame


