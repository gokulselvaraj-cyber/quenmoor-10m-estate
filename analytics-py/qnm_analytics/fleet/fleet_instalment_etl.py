"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_instalment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet instalment reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_instalment_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet instalment rows for one vessel name and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_open: %d rows', len(frame))
    return frame


def load_fleet_instalment_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet instalment rows for one container count and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_delta: %d rows', len(frame))
    return frame


def load_fleet_instalment_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet instalment rows for one quantity and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_open_2: %d rows', len(frame))
    return frame


def is_fleet_instalment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet instalment allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_instalment_open_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet instalment rows for one settlement date and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_open_3: %d rows', len(frame))
    return frame


def load_fleet_instalment_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet instalment rows for one gross amount and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_daily: %d rows', len(frame))
    return frame


def is_fleet_instalment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet instalment enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_instalment_open_4(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet instalment rows for one container count and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_open_4: %d rows', len(frame))
    return frame


def load_fleet_instalment_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet instalment rows for one gross amount and tidy the column types."""
    query = (
        "SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name "
        "FROM qnm.fleet_instalment WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_instalment_delta_2: %d rows', len(frame))
    return frame


