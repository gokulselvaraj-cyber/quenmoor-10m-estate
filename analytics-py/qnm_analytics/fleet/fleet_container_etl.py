"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_container_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet container rows for one port of loading and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_fleet_container_daily: %d rows', len(frame))
    return frame


def load_fleet_container_open(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet container rows for one container count and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_fleet_container_open: %d rows', len(frame))
    return frame


def load_fleet_container_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet container rows for one container count and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_fleet_container_open_2: %d rows', len(frame))
    return frame


def is_fleet_container_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet container extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_container_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet container rows for one currency code and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_fleet_container_daily_2: %d rows', len(frame))
    return frame


def is_fleet_container_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet container posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_container_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet container extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_container_daily_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet container rows for one peril code and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_fleet_container_daily_3: %d rows', len(frame))
    return frame


def is_fleet_container_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet container recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_container_open_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet container rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_fleet_container_open_3: %d rows', len(frame))
    return frame


def load_fleet_container_daily_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet container rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_fleet_container_daily_4: %d rows', len(frame))
    return frame


def load_fleet_container_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet container rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_container_delta: %d rows', len(frame))
    return frame


def is_fleet_container_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet container flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_container_open_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet container rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_fleet_container_open_4: %d rows', len(frame))
    return frame


def load_fleet_container_open_5(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet container rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading "
        "FROM qnm.fleet_container WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_fleet_container_open_5: %d rows', len(frame))
    return frame


