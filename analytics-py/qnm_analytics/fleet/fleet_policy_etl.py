"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_policy_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet policy recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_policy_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet policy rows for one remarks and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_fleet_policy_daily: %d rows', len(frame))
    return frame


def load_fleet_policy_open(conn, policy_no: str) -> pd.DataFrame:
    """Read the fleet policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE policy_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    log.info('load_fleet_policy_open: %d rows', len(frame))
    return frame


def load_fleet_policy_daily_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the fleet policy rows for one gross amount and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE gross_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_fleet_policy_daily_2: %d rows', len(frame))
    return frame


def load_fleet_policy_delta(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet policy rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    log.info('load_fleet_policy_delta: %d rows', len(frame))
    return frame


def load_fleet_policy_delta_2(conn, policy_no: str) -> pd.DataFrame:
    """Read the fleet policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE policy_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    log.info('load_fleet_policy_delta_2: %d rows', len(frame))
    return frame


def load_fleet_policy_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet policy rows for one tax amount and tidy the column types."""
    query = (
        "SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name "
        "FROM qnm.fleet_policy WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_fleet_policy_daily_3: %d rows', len(frame))
    return frame


