"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_allocation_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet allocation rows for one line count and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_delta: %d rows', len(frame))
    return frame


def is_fleet_allocation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet allocation extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_allocation_open(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet allocation rows for one line count and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_open: %d rows', len(frame))
    return frame


def load_fleet_allocation_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet allocation rows for one line count and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_open_2: %d rows', len(frame))
    return frame


def load_fleet_allocation_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet allocation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_daily: %d rows', len(frame))
    return frame


def is_fleet_allocation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet allocation reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_allocation_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet allocation rows for one container count and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_delta_2: %d rows', len(frame))
    return frame


def load_fleet_allocation_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet allocation rows for one created ts and tidy the column types."""
    query = (
        "SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count "
        "FROM qnm.fleet_allocation WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_fleet_allocation_delta_3: %d rows', len(frame))
    return frame


def is_fleet_allocation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet allocation extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


