"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_allocation_open(conn, country_code: str) -> pd.DataFrame:
    """Read the hull allocation rows for one country code and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_open: %d rows', len(frame))
    return frame


def load_hull_allocation_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull allocation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_open_2: %d rows', len(frame))
    return frame


def load_hull_allocation_open_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the hull allocation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE approved_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_open_3: %d rows', len(frame))
    return frame


def is_hull_allocation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull allocation flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_allocation_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the hull allocation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE approved_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_period: %d rows', len(frame))
    return frame


def load_hull_allocation_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull allocation rows for one insured name and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_period_2: %d rows', len(frame))
    return frame


def is_hull_allocation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull allocation screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_allocation_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull allocation reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_allocation_period_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull allocation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_period_3: %d rows', len(frame))
    return frame


def load_hull_allocation_delta(conn, allocation_no: str) -> pd.DataFrame:
    """Read the hull allocation rows for one allocation no and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE allocation_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(allocation_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_delta: %d rows', len(frame))
    return frame


def load_hull_allocation_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the hull allocation rows for one country code and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_daily: %d rows', len(frame))
    return frame


def load_hull_allocation_open_4(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull allocation rows for one insured name and tidy the column types."""
    query = (
        "SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date "
        "FROM qnm.hull_allocation WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_hull_allocation_open_4: %d rows', len(frame))
    return frame


