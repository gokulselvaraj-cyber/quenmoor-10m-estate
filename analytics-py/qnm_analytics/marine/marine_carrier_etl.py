"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_carrier_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine carrier rows for one updated ts and tidy the column types."""
    query = (
        "SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge "
        "FROM qnm.marine_carrier WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_marine_carrier_daily: %d rows', len(frame))
    return frame


def load_marine_carrier_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge "
        "FROM qnm.marine_carrier WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_marine_carrier_daily_2: %d rows', len(frame))
    return frame


def is_marine_carrier_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine carrier validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_carrier_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the marine carrier rows for one port of loading and tidy the column types."""
    query = (
        "SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge "
        "FROM qnm.marine_carrier WHERE port_of_loading = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_marine_carrier_delta: %d rows', len(frame))
    return frame


def is_marine_carrier_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine carrier reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_carrier_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the marine carrier rows for one port of loading and tidy the column types."""
    query = (
        "SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge "
        "FROM qnm.marine_carrier WHERE port_of_loading = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_marine_carrier_delta_2: %d rows', len(frame))
    return frame


