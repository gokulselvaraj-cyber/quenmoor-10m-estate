"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_instalment_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the offshore instalment rows for one approved flag and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE approved_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_open: %d rows', len(frame))
    return frame


def load_offshore_instalment_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore instalment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_delta: %d rows', len(frame))
    return frame


def load_offshore_instalment_delta_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore instalment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_delta_2: %d rows', len(frame))
    return frame


def is_offshore_instalment_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore instalment screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_instalment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore instalment reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_instalment_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the offshore instalment rows for one contact email and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE contact_email = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_period: %d rows', len(frame))
    return frame


def load_offshore_instalment_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore instalment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_daily: %d rows', len(frame))
    return frame


def load_offshore_instalment_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore instalment rows for one quantity and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_delta_3: %d rows', len(frame))
    return frame


def load_offshore_instalment_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore instalment rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount "
        "FROM qnm.offshore_instalment WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_instalment_period_2: %d rows', len(frame))
    return frame


