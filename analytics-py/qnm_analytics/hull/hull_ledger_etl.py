"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_ledger_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the hull ledger rows for one line count and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_daily: %d rows', len(frame))
    return frame


def is_hull_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull ledger re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_ledger_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull ledger posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_ledger_period(conn, priority: int) -> pd.DataFrame:
    """Read the hull ledger rows for one priority and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_period: %d rows', len(frame))
    return frame


def load_hull_ledger_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the hull ledger rows for one remarks and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_daily_2: %d rows', len(frame))
    return frame


def load_hull_ledger_daily_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull ledger rows for one port of loading and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_daily_3: %d rows', len(frame))
    return frame


def is_hull_ledger_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull ledger re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_ledger_open(conn, ledger_no: str) -> pd.DataFrame:
    """Read the hull ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE ledger_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_open: %d rows', len(frame))
    return frame


def load_hull_ledger_delta(conn, ledger_no: str) -> pd.DataFrame:
    """Read the hull ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE ledger_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_delta: %d rows', len(frame))
    return frame


def is_hull_ledger_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull ledger approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_ledger_open_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull ledger rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount "
        "FROM qnm.hull_ledger WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_ledger_open_2: %d rows', len(frame))
    return frame


