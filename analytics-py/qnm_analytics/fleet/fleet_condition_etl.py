"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_condition_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the fleet condition rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE reserve_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_daily: %d rows', len(frame))
    return frame


def load_fleet_condition_period(conn, condition_no: str) -> pd.DataFrame:
    """Read the fleet condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE condition_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_period: %d rows', len(frame))
    return frame


def is_fleet_condition_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet condition enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_condition_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the fleet condition rows for one quantity and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE quantity = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_daily_2: %d rows', len(frame))
    return frame


def is_fleet_condition_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet condition loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_condition_daily_3(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet condition rows for one remarks and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_daily_3: %d rows', len(frame))
    return frame


def is_fleet_condition_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet condition approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_condition_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet condition rows for one effective date and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_open: %d rows', len(frame))
    return frame


def load_fleet_condition_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet condition rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_delta: %d rows', len(frame))
    return frame


def load_fleet_condition_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet condition rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref "
        "FROM qnm.fleet_condition WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_condition_open_2: %d rows', len(frame))
    return frame


