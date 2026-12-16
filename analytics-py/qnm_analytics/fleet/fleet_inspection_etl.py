"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_inspection_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the fleet inspection rows for one net amount and tidy the column types."""
    query = (
        "SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount "
        "FROM qnm.fleet_inspection WHERE net_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_inspection_period: %d rows', len(frame))
    return frame


def is_fleet_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet inspection reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_inspection_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet inspection rows for one container count and tidy the column types."""
    query = (
        "SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount "
        "FROM qnm.fleet_inspection WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_inspection_period_2: %d rows', len(frame))
    return frame


def is_fleet_inspection_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet inspection re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet inspection reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_inspection_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet inspection rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount "
        "FROM qnm.fleet_inspection WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_inspection_delta: %d rows', len(frame))
    return frame


