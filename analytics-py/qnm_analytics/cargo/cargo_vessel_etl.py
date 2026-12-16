"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_vessel_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo vessel rows for one net amount and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_daily: %d rows', len(frame))
    return frame


def is_cargo_vessel_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo vessel enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_vessel_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo vessel rows for one approved flag and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_delta: %d rows', len(frame))
    return frame


def load_cargo_vessel_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the cargo vessel rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE reserve_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_open: %d rows', len(frame))
    return frame


def load_cargo_vessel_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the cargo vessel rows for one vessel name and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE vessel_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_daily_2: %d rows', len(frame))
    return frame


def load_cargo_vessel_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the cargo vessel rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE gross_weight_kg = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_period: %d rows', len(frame))
    return frame


def load_cargo_vessel_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo vessel rows for one net amount and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_period_2: %d rows', len(frame))
    return frame


def is_cargo_vessel_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo vessel approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_vessel_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo vessel posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_vessel_delta_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo vessel rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_delta_2: %d rows', len(frame))
    return frame


def load_cargo_vessel_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the cargo vessel rows for one peril code and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE peril_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_delta_3: %d rows', len(frame))
    return frame


def load_cargo_vessel_open_2(conn, vessel_no: str) -> pd.DataFrame:
    """Read the cargo vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg "
        "FROM qnm.cargo_vessel WHERE vessel_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_vessel_open_2: %d rows', len(frame))
    return frame


def is_cargo_vessel_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo vessel recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


