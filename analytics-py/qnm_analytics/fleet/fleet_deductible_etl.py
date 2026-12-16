"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_deductible_daily(conn, priority: int) -> pd.DataFrame:
    """Read the fleet deductible rows for one priority and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_daily: %d rows', len(frame))
    return frame


def load_fleet_deductible_open(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet deductible rows for one quantity and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_open: %d rows', len(frame))
    return frame


def load_fleet_deductible_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_delta: %d rows', len(frame))
    return frame


def load_fleet_deductible_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet deductible rows for one vessel name and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_open_2: %d rows', len(frame))
    return frame


def load_fleet_deductible_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet deductible rows for one vessel name and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_period: %d rows', len(frame))
    return frame


def is_fleet_deductible_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet deductible recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_deductible_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet deductible allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_deductible_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet deductible posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_deductible_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet deductible loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_deductible_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet deductible rows for one line count and tidy the column types."""
    query = (
        "SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count "
        "FROM qnm.fleet_deductible WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_deductible_delta_2: %d rows', len(frame))
    return frame


def is_fleet_deductible_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet deductible screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


