"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_reserve_period(conn, created_by: str) -> pd.DataFrame:
    """Read the fleet reserve rows for one created by and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE created_by = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_fleet_reserve_period: %d rows', len(frame))
    return frame


def load_fleet_reserve_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet reserve rows for one lien flag and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_fleet_reserve_period_2: %d rows', len(frame))
    return frame


def load_fleet_reserve_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the fleet reserve rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE cancelled_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_fleet_reserve_open: %d rows', len(frame))
    return frame


def is_fleet_reserve_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet reserve reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_reserve_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet reserve rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_fleet_reserve_open_2: %d rows', len(frame))
    return frame


def load_fleet_reserve_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet reserve rows for one remarks and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_fleet_reserve_delta: %d rows', len(frame))
    return frame


def load_fleet_reserve_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet reserve rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks "
        "FROM qnm.fleet_reserve WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_fleet_reserve_open_3: %d rows', len(frame))
    return frame


