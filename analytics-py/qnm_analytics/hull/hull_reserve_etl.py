"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_reserve_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull reserve loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_reserve_daily(conn, priority: int) -> pd.DataFrame:
    """Read the hull reserve rows for one priority and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_reserve_daily: %d rows', len(frame))
    return frame


def load_hull_reserve_open(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull reserve rows for one hull ref and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    log.info('load_hull_reserve_open: %d rows', len(frame))
    return frame


def load_hull_reserve_open_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the hull reserve rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE port_of_discharge = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_hull_reserve_open_2: %d rows', len(frame))
    return frame


def is_hull_reserve_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull reserve re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_reserve_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull reserve rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_hull_reserve_delta: %d rows', len(frame))
    return frame


def load_hull_reserve_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the hull reserve rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE port_of_discharge = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_hull_reserve_period: %d rows', len(frame))
    return frame


def load_hull_reserve_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull reserve rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority "
        "FROM qnm.hull_reserve WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    log.info('load_hull_reserve_daily_2: %d rows', len(frame))
    return frame


