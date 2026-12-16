"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_condition_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull condition rows for one sum insured and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_delta: %d rows', len(frame))
    return frame


def is_hull_condition_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull condition recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_condition_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_period: %d rows', len(frame))
    return frame


def load_hull_condition_delta_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_delta_2: %d rows', len(frame))
    return frame


def load_hull_condition_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the hull condition rows for one quantity and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_delta_3: %d rows', len(frame))
    return frame


def load_hull_condition_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_open: %d rows', len(frame))
    return frame


def load_hull_condition_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull condition rows for one lien flag and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_open_2: %d rows', len(frame))
    return frame


def load_hull_condition_delta_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref "
        "FROM qnm.hull_condition WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_condition_delta_4: %d rows', len(frame))
    return frame


