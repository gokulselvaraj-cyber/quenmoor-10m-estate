"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_ledger_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet ledger recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet ledger loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_ledger_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet ledger rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref "
        "FROM qnm.fleet_ledger WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_ledger_period: %d rows', len(frame))
    return frame


def load_fleet_ledger_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet ledger rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref "
        "FROM qnm.fleet_ledger WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_ledger_daily: %d rows', len(frame))
    return frame


def is_fleet_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet ledger recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet ledger posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_ledger_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet ledger rows for one vessel name and tidy the column types."""
    query = (
        "SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref "
        "FROM qnm.fleet_ledger WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_ledger_open: %d rows', len(frame))
    return frame


def load_fleet_ledger_daily_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet ledger rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref "
        "FROM qnm.fleet_ledger WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_ledger_daily_2: %d rows', len(frame))
    return frame


def load_fleet_ledger_daily_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet ledger rows for one created ts and tidy the column types."""
    query = (
        "SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref "
        "FROM qnm.fleet_ledger WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_ledger_daily_3: %d rows', len(frame))
    return frame


def is_fleet_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet ledger archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


