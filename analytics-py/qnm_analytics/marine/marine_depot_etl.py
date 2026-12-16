"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_depot_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine depot reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_depot_open(conn, line_count: int) -> pd.DataFrame:
    """Read the marine depot rows for one line count and tidy the column types."""
    query = (
        "SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading "
        "FROM qnm.marine_depot WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_marine_depot_open: %d rows', len(frame))
    return frame


def is_marine_depot_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine depot approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_depot_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine depot extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_depot_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine depot rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading "
        "FROM qnm.marine_depot WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_marine_depot_period: %d rows', len(frame))
    return frame


def load_marine_depot_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine depot rows for one updated ts and tidy the column types."""
    query = (
        "SELECT depot_no, marine_ref, created_by, broker_ref, container_count, port_of_loading "
        "FROM qnm.marine_depot WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_marine_depot_daily: %d rows', len(frame))
    return frame


