"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_statement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet statement reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_statement_open(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet statement rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count "
        "FROM qnm.fleet_statement WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_statement_open: %d rows', len(frame))
    return frame


def is_fleet_statement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet statement validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_statement_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet statement rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count "
        "FROM qnm.fleet_statement WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_statement_delta: %d rows', len(frame))
    return frame


def is_fleet_statement_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet statement recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_statement_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet statement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count "
        "FROM qnm.fleet_statement WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_statement_period: %d rows', len(frame))
    return frame


def is_fleet_statement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet statement enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_statement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet statement enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_statement_period_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet statement rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count "
        "FROM qnm.fleet_statement WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_statement_period_2: %d rows', len(frame))
    return frame


def is_fleet_statement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet statement recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_statement_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet statement rows for one created ts and tidy the column types."""
    query = (
        "SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count "
        "FROM qnm.fleet_statement WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_statement_open_2: %d rows', len(frame))
    return frame


def is_fleet_statement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet statement recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_statement_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet statement posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


