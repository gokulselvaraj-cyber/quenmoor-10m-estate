"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_renewal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull renewal posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_renewal_open(conn, priority: int) -> pd.DataFrame:
    """Read the hull renewal rows for one priority and tidy the column types."""
    query = (
        "SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured "
        "FROM qnm.hull_renewal WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_renewal_open: %d rows', len(frame))
    return frame


def load_hull_renewal_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull renewal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured "
        "FROM qnm.hull_renewal WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_renewal_daily: %d rows', len(frame))
    return frame


def load_hull_renewal_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the hull renewal rows for one priority and tidy the column types."""
    query = (
        "SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured "
        "FROM qnm.hull_renewal WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_renewal_daily_2: %d rows', len(frame))
    return frame


def load_hull_renewal_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the hull renewal rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured "
        "FROM qnm.hull_renewal WHERE port_of_discharge = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_renewal_period: %d rows', len(frame))
    return frame


def load_hull_renewal_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull renewal rows for one cargo class and tidy the column types."""
    query = (
        "SELECT renewal_no, hull_ref, net_amount, priority, insured_name, sum_insured "
        "FROM qnm.hull_renewal WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_hull_renewal_open_2: %d rows', len(frame))
    return frame


