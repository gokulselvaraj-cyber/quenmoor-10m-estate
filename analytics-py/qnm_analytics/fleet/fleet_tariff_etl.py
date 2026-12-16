"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_tariff_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet tariff rows for one effective date and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_open: %d rows', len(frame))
    return frame


def is_fleet_tariff_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet tariff extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_tariff_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet tariff rows for one container count and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_open_2: %d rows', len(frame))
    return frame


def load_fleet_tariff_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet tariff rows for one sum insured and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_daily: %d rows', len(frame))
    return frame


def is_fleet_tariff_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet tariff flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_tariff_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_period: %d rows', len(frame))
    return frame


def is_fleet_tariff_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet tariff reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_tariff_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet tariff recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_tariff_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet tariff re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_tariff_open_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet tariff rows for one cargo class and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_open_3: %d rows', len(frame))
    return frame


def load_fleet_tariff_open_4(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet tariff rows for one cargo class and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_open_4: %d rows', len(frame))
    return frame


def load_fleet_tariff_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_delta: %d rows', len(frame))
    return frame


def load_fleet_tariff_open_5(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet tariff rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT tariff_no, fleet_ref, sum_insured, treaty_ref, container_count, voyage_ref "
        "FROM qnm.fleet_tariff WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_tariff_open_5: %d rows', len(frame))
    return frame


