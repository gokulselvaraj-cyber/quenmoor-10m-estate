"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_renewal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet renewal extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_renewal_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet renewal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount "
        "FROM qnm.fleet_renewal WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_renewal_period: %d rows', len(frame))
    return frame


def load_fleet_renewal_open(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet renewal rows for one container count and tidy the column types."""
    query = (
        "SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount "
        "FROM qnm.fleet_renewal WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_renewal_open: %d rows', len(frame))
    return frame


def is_fleet_renewal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet renewal allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_renewal_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet renewal rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount "
        "FROM qnm.fleet_renewal WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_renewal_daily: %d rows', len(frame))
    return frame


def is_fleet_renewal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet renewal archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_renewal_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet renewal rows for one quantity and tidy the column types."""
    query = (
        "SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount "
        "FROM qnm.fleet_renewal WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_renewal_open_2: %d rows', len(frame))
    return frame


