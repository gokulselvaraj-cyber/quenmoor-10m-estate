"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_treaty_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet treaty rows for one lien flag and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_daily: %d rows', len(frame))
    return frame


def load_fleet_treaty_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet treaty rows for one cargo class and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_period: %d rows', len(frame))
    return frame


def load_fleet_treaty_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet treaty rows for one tax amount and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_delta: %d rows', len(frame))
    return frame


def is_fleet_treaty_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet treaty reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_treaty_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet treaty rows for one remarks and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_delta_2: %d rows', len(frame))
    return frame


def load_fleet_treaty_period_2(conn, treaty_no: str) -> pd.DataFrame:
    """Read the fleet treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE treaty_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_period_2: %d rows', len(frame))
    return frame


def load_fleet_treaty_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the fleet treaty rows for one priority and tidy the column types."""
    query = (
        "SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount "
        "FROM qnm.fleet_treaty WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_treaty_daily_2: %d rows', len(frame))
    return frame


