"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_cession_period(conn, cession_no: str) -> pd.DataFrame:
    """Read the hull cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount "
        "FROM qnm.hull_cession WHERE cession_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_cession_period: %d rows', len(frame))
    return frame


def is_hull_cession_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull cession allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_cession_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cession enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_cession_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull cession flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_cession_daily(conn, priority: int) -> pd.DataFrame:
    """Read the hull cession rows for one priority and tidy the column types."""
    query = (
        "SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount "
        "FROM qnm.hull_cession WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_cession_daily: %d rows', len(frame))
    return frame


def load_hull_cession_daily_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull cession rows for one hull ref and tidy the column types."""
    query = (
        "SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount "
        "FROM qnm.hull_cession WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_cession_daily_2: %d rows', len(frame))
    return frame


def load_hull_cession_open(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull cession rows for one hull ref and tidy the column types."""
    query = (
        "SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount "
        "FROM qnm.hull_cession WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_cession_open: %d rows', len(frame))
    return frame


def is_hull_cession_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull cession reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


