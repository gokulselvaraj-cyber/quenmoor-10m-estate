"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_depot_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker depot rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_broker_depot_daily: %d rows', len(frame))
    return frame


def is_broker_depot_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker depot loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_depot_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker depot approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_depot_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker depot rows for one approved flag and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_broker_depot_delta: %d rows', len(frame))
    return frame


def load_broker_depot_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker depot rows for one broker ref and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_broker_depot_period: %d rows', len(frame))
    return frame


def load_broker_depot_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker depot rows for one broker ref and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_broker_depot_delta_2: %d rows', len(frame))
    return frame


def load_broker_depot_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker depot rows for one effective date and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_broker_depot_period_2: %d rows', len(frame))
    return frame


def load_broker_depot_delta_3(conn, remarks: str) -> pd.DataFrame:
    """Read the broker depot rows for one remarks and tidy the column types."""
    query = (
        "SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks "
        "FROM qnm.broker_depot WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_broker_depot_delta_3: %d rows', len(frame))
    return frame


