"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_audit_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the hull audit rows for one line count and tidy the column types."""
    query = (
        "SELECT audit_no, hull_ref, cargo_class, line_count, created_ts, voyage_ref "
        "FROM qnm.hull_audit WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_audit_daily: %d rows', len(frame))
    return frame


def load_hull_audit_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull audit rows for one created ts and tidy the column types."""
    query = (
        "SELECT audit_no, hull_ref, cargo_class, line_count, created_ts, voyage_ref "
        "FROM qnm.hull_audit WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_audit_open: %d rows', len(frame))
    return frame


def is_hull_audit_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull audit screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_audit_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull audit extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_audit_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull audit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT audit_no, hull_ref, cargo_class, line_count, created_ts, voyage_ref "
        "FROM qnm.hull_audit WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_audit_daily_2: %d rows', len(frame))
    return frame


