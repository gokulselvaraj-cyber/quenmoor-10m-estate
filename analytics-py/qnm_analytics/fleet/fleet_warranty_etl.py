"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_warranty_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet warranty rows for one settlement date and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_fleet_warranty_period: %d rows', len(frame))
    return frame


def is_fleet_warranty_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet warranty reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_warranty_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet warranty rows for one settlement date and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_fleet_warranty_open: %d rows', len(frame))
    return frame


def load_fleet_warranty_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet warranty rows for one port of loading and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_fleet_warranty_delta: %d rows', len(frame))
    return frame


def load_fleet_warranty_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet warranty rows for one insured name and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_fleet_warranty_period_2: %d rows', len(frame))
    return frame


def load_fleet_warranty_daily(conn, warranty_no: str) -> pd.DataFrame:
    """Read the fleet warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE warranty_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    log.info('load_fleet_warranty_daily: %d rows', len(frame))
    return frame


def is_fleet_warranty_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_warranty_daily_2(conn, warranty_no: str) -> pd.DataFrame:
    """Read the fleet warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge "
        "FROM qnm.fleet_warranty WHERE warranty_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    log.info('load_fleet_warranty_daily_2: %d rows', len(frame))
    return frame


