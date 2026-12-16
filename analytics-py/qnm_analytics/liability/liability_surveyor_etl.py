"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_surveyor_period(conn, remarks: str) -> pd.DataFrame:
    """Read the liability surveyor rows for one remarks and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_period: %d rows', len(frame))
    return frame


def load_liability_surveyor_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability surveyor rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_period_2: %d rows', len(frame))
    return frame


def load_liability_surveyor_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the liability surveyor rows for one container count and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_delta: %d rows', len(frame))
    return frame


def load_liability_surveyor_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability surveyor rows for one approved flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_daily: %d rows', len(frame))
    return frame


def is_liability_surveyor_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability surveyor extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_surveyor_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability surveyor rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_daily_2: %d rows', len(frame))
    return frame


def is_liability_surveyor_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability surveyor recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_surveyor_open(conn, container_count: int) -> pd.DataFrame:
    """Read the liability surveyor rows for one container count and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_open: %d rows', len(frame))
    return frame


def load_liability_surveyor_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability surveyor rows for one approved flag and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_open_2: %d rows', len(frame))
    return frame


def is_liability_surveyor_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability surveyor re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_surveyor_delta_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability surveyor rows for one liability ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_delta_2: %d rows', len(frame))
    return frame


def is_liability_surveyor_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability surveyor reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_surveyor_period_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability surveyor rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name "
        "FROM qnm.liability_surveyor WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_surveyor_period_3: %d rows', len(frame))
    return frame


