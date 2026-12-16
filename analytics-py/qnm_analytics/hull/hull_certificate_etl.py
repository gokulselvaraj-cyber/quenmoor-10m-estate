"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_certificate_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull certificate rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period: %d rows', len(frame))
    return frame


def load_hull_certificate_period_2(conn, certificate_no: str) -> pd.DataFrame:
    """Read the hull certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE certificate_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_2: %d rows', len(frame))
    return frame


def load_hull_certificate_period_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull certificate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_3: %d rows', len(frame))
    return frame


def load_hull_certificate_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull certificate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_open: %d rows', len(frame))
    return frame


def load_hull_certificate_period_4(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull certificate rows for one hull ref and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_4: %d rows', len(frame))
    return frame


def load_hull_certificate_period_5(conn, certificate_no: str) -> pd.DataFrame:
    """Read the hull certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE certificate_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_5: %d rows', len(frame))
    return frame


def load_hull_certificate_period_6(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull certificate rows for one currency code and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_6: %d rows', len(frame))
    return frame


def load_hull_certificate_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull certificate rows for one lien flag and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_open_2: %d rows', len(frame))
    return frame


def is_hull_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull certificate flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_certificate_period_7(conn, priority: int) -> pd.DataFrame:
    """Read the hull certificate rows for one priority and tidy the column types."""
    query = (
        "SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority "
        "FROM qnm.hull_certificate WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_certificate_period_7: %d rows', len(frame))
    return frame


