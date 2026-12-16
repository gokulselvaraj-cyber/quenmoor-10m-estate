"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_limit_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the project limit rows for one line count and tidy the column types."""
    query = (
        "SELECT limit_no, project_ref, line_count, priority, cancelled_flag, surveyor_ref "
        "FROM qnm.project_limit WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_project_limit_daily: %d rows', len(frame))
    return frame


def is_project_limit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project limit loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_limit_delta(conn, limit_no: str) -> pd.DataFrame:
    """Read the project limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, project_ref, line_count, priority, cancelled_flag, surveyor_ref "
        "FROM qnm.project_limit WHERE limit_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    log.info('load_project_limit_delta: %d rows', len(frame))
    return frame


def is_project_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project limit enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_limit_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project limit rows for one net amount and tidy the column types."""
    query = (
        "SELECT limit_no, project_ref, line_count, priority, cancelled_flag, surveyor_ref "
        "FROM qnm.project_limit WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_project_limit_open: %d rows', len(frame))
    return frame


