"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_referral_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore referral validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_referral_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore referral reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_referral_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore referral rows for one created ts and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_daily: %d rows', len(frame))
    return frame


def is_offshore_referral_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore referral flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_referral_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore referral re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_referral_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore referral rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_period: %d rows', len(frame))
    return frame


def load_offshore_referral_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore referral rows for one updated ts and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_period_2: %d rows', len(frame))
    return frame


def load_offshore_referral_period_3(conn, referral_no: str) -> pd.DataFrame:
    """Read the offshore referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE referral_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_period_3: %d rows', len(frame))
    return frame


def is_offshore_referral_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore referral validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_referral_daily_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore referral rows for one insured name and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_daily_2: %d rows', len(frame))
    return frame


def load_offshore_referral_open(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore referral rows for one container count and tidy the column types."""
    query = (
        "SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts "
        "FROM qnm.offshore_referral WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_offshore_referral_open: %d rows', len(frame))
    return frame


