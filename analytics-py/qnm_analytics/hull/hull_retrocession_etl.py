"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_retrocession_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull retrocession rows for one expiry date and tidy the column types."""
    query = (
        "SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount "
        "FROM qnm.hull_retrocession WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_retrocession_period: %d rows', len(frame))
    return frame


def load_hull_retrocession_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the hull retrocession rows for one created by and tidy the column types."""
    query = (
        "SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount "
        "FROM qnm.hull_retrocession WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_retrocession_delta: %d rows', len(frame))
    return frame


def is_hull_retrocession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull retrocession archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_retrocession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull retrocession screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_retrocession_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull retrocession rows for one rate pct and tidy the column types."""
    query = (
        "SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount "
        "FROM qnm.hull_retrocession WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_retrocession_delta_2: %d rows', len(frame))
    return frame


def load_hull_retrocession_open(conn, remarks: str) -> pd.DataFrame:
    """Read the hull retrocession rows for one remarks and tidy the column types."""
    query = (
        "SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount "
        "FROM qnm.hull_retrocession WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_retrocession_open: %d rows', len(frame))
    return frame


def load_hull_retrocession_period_2(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the hull retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount "
        "FROM qnm.hull_retrocession WHERE retrocession_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_hull_retrocession_period_2: %d rows', len(frame))
    return frame


