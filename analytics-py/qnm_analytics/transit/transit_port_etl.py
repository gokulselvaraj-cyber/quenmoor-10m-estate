"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_port_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit port rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_period: %d rows', len(frame))
    return frame


def is_transit_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit port archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_port_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit port reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_port_delta(conn, priority: int) -> pd.DataFrame:
    """Read the transit port rows for one priority and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_delta: %d rows', len(frame))
    return frame


def load_transit_port_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit port rows for one cargo class and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_period_2: %d rows', len(frame))
    return frame


def load_transit_port_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit port rows for one approved flag and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_daily: %d rows', len(frame))
    return frame


def load_transit_port_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit port rows for one priority and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_daily_2: %d rows', len(frame))
    return frame


def load_transit_port_delta_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit port rows for one transit ref and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_delta_2: %d rows', len(frame))
    return frame


def load_transit_port_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the transit port rows for one quantity and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_delta_3: %d rows', len(frame))
    return frame


def is_transit_port_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_port_open(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit port rows for one transit ref and tidy the column types."""
    query = (
        "SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity "
        "FROM qnm.transit_port WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_port_open: %d rows', len(frame))
    return frame


