"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_excess_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet excess archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_excess_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet excess rows for one rate pct and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_period: %d rows', len(frame))
    return frame


def load_fleet_excess_delta(conn, priority: int) -> pd.DataFrame:
    """Read the fleet excess rows for one priority and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE priority = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_delta: %d rows', len(frame))
    return frame


def load_fleet_excess_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet excess rows for one approved flag and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_delta_2: %d rows', len(frame))
    return frame


def is_fleet_excess_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet excess re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_excess_delta_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet excess rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_delta_3: %d rows', len(frame))
    return frame


def load_fleet_excess_period_2(conn, excess_no: str) -> pd.DataFrame:
    """Read the fleet excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE excess_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_period_2: %d rows', len(frame))
    return frame


def is_fleet_excess_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet excess enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_excess_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet excess rows for one broker ref and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_open: %d rows', len(frame))
    return frame


def load_fleet_excess_delta_4(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet excess rows for one sum insured and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_delta_4: %d rows', len(frame))
    return frame


def is_fleet_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet excess extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_excess_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet excess rows for one approved flag and tidy the column types."""
    query = (
        "SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured "
        "FROM qnm.fleet_excess WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_excess_open_2: %d rows', len(frame))
    return frame


