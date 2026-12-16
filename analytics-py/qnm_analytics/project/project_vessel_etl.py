"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_vessel_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project vessel rows for one settlement date and tidy the column types."""
    query = (
        "SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity "
        "FROM qnm.project_vessel WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_project_vessel_period: %d rows', len(frame))
    return frame


def load_project_vessel_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project vessel rows for one settlement date and tidy the column types."""
    query = (
        "SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity "
        "FROM qnm.project_vessel WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_project_vessel_delta: %d rows', len(frame))
    return frame


def load_project_vessel_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the project vessel rows for one line count and tidy the column types."""
    query = (
        "SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity "
        "FROM qnm.project_vessel WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_project_vessel_delta_2: %d rows', len(frame))
    return frame


def load_project_vessel_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the project vessel rows for one priority and tidy the column types."""
    query = (
        "SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity "
        "FROM qnm.project_vessel WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_project_vessel_period_2: %d rows', len(frame))
    return frame


def is_project_vessel_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project vessel loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_vessel_period_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project vessel rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity "
        "FROM qnm.project_vessel WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_project_vessel_period_3: %d rows', len(frame))
    return frame


