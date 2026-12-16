"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_coverage_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit coverage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_daily: %d rows', len(frame))
    return frame


def load_transit_coverage_period(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit coverage rows for one transit ref and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_period: %d rows', len(frame))
    return frame


def load_transit_coverage_delta(conn, priority: int) -> pd.DataFrame:
    """Read the transit coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_delta: %d rows', len(frame))
    return frame


def load_transit_coverage_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit coverage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_open: %d rows', len(frame))
    return frame


def load_transit_coverage_delta_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the transit coverage rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE reserve_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_delta_2: %d rows', len(frame))
    return frame


def load_transit_coverage_period_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit coverage rows for one transit ref and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_period_2: %d rows', len(frame))
    return frame


def is_transit_coverage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit coverage screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_coverage_open_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit coverage rows for one expiry date and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_open_2: %d rows', len(frame))
    return frame


def is_transit_coverage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit coverage approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_coverage_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_daily_2: %d rows', len(frame))
    return frame


def is_transit_coverage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit coverage reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_coverage_open_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit coverage rows for one expiry date and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_open_3: %d rows', len(frame))
    return frame


def load_transit_coverage_period_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit coverage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name "
        "FROM qnm.transit_coverage WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_coverage_period_3: %d rows', len(frame))
    return frame


