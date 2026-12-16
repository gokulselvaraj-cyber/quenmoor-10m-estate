"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_adjuster_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the hull adjuster rows for one created by and tidy the column types."""
    query = (
        "SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref "
        "FROM qnm.hull_adjuster WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_hull_adjuster_delta: %d rows', len(frame))
    return frame


def load_hull_adjuster_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull adjuster rows for one gross amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref "
        "FROM qnm.hull_adjuster WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_hull_adjuster_period: %d rows', len(frame))
    return frame


def is_hull_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull adjuster re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_adjuster_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the hull adjuster rows for one container count and tidy the column types."""
    query = (
        "SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref "
        "FROM qnm.hull_adjuster WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_hull_adjuster_delta_2: %d rows', len(frame))
    return frame


def load_hull_adjuster_open(conn, container_count: int) -> pd.DataFrame:
    """Read the hull adjuster rows for one container count and tidy the column types."""
    query = (
        "SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref "
        "FROM qnm.hull_adjuster WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_hull_adjuster_open: %d rows', len(frame))
    return frame


def load_hull_adjuster_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the hull adjuster rows for one created by and tidy the column types."""
    query = (
        "SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref "
        "FROM qnm.hull_adjuster WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_hull_adjuster_daily: %d rows', len(frame))
    return frame


