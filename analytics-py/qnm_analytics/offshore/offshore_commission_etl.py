"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_commission_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore commission recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_commission_delta(conn, commission_no: str) -> pd.DataFrame:
    """Read the offshore commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE commission_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_delta: %d rows', len(frame))
    return frame


def is_offshore_commission_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore commission enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_commission_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore commission rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_daily: %d rows', len(frame))
    return frame


def is_offshore_commission_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore commission reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_commission_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore commission rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_period: %d rows', len(frame))
    return frame


def load_offshore_commission_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the offshore commission rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE cancelled_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_daily_2: %d rows', len(frame))
    return frame


def load_offshore_commission_period_2(conn, commission_no: str) -> pd.DataFrame:
    """Read the offshore commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE commission_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_period_2: %d rows', len(frame))
    return frame


def load_offshore_commission_delta_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore commission rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref "
        "FROM qnm.offshore_commission WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_commission_delta_2: %d rows', len(frame))
    return frame


def is_offshore_commission_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore commission recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


