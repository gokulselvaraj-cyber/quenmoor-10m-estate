"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_surveyor_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet surveyor rows for one port of loading and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_delta: %d rows', len(frame))
    return frame


def load_fleet_surveyor_daily(conn, priority: int) -> pd.DataFrame:
    """Read the fleet surveyor rows for one priority and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_daily: %d rows', len(frame))
    return frame


def load_fleet_surveyor_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet surveyor rows for one container count and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_fleet_surveyor_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet surveyor rows for one currency code and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_daily_2: %d rows', len(frame))
    return frame


def load_fleet_surveyor_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet surveyor rows for one vessel name and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_delta_3: %d rows', len(frame))
    return frame


def is_fleet_surveyor_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet surveyor enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_surveyor_daily_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the fleet surveyor rows for one port of loading and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE port_of_loading = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_daily_3: %d rows', len(frame))
    return frame


def load_fleet_surveyor_daily_4(conn, surveyor_no: str) -> pd.DataFrame:
    """Read the fleet surveyor rows for one surveyor no and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE surveyor_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_daily_4: %d rows', len(frame))
    return frame


def is_fleet_surveyor_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet surveyor approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_surveyor_daily_5(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet surveyor rows for one sum insured and tidy the column types."""
    query = (
        "SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority "
        "FROM qnm.fleet_surveyor WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_fleet_surveyor_daily_5: %d rows', len(frame))
    return frame


