"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_ledger_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit ledger reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit ledger re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_ledger_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit ledger rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured "
        "FROM qnm.transit_ledger WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_ledger_open: %d rows', len(frame))
    return frame


def load_transit_ledger_delta(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit ledger rows for one transit ref and tidy the column types."""
    query = (
        "SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured "
        "FROM qnm.transit_ledger WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_ledger_delta: %d rows', len(frame))
    return frame


def load_transit_ledger_daily(conn, priority: int) -> pd.DataFrame:
    """Read the transit ledger rows for one priority and tidy the column types."""
    query = (
        "SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured "
        "FROM qnm.transit_ledger WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_ledger_daily: %d rows', len(frame))
    return frame


def is_transit_ledger_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit ledger reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_ledger_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit ledger rows for one effective date and tidy the column types."""
    query = (
        "SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured "
        "FROM qnm.transit_ledger WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_ledger_daily_2: %d rows', len(frame))
    return frame


