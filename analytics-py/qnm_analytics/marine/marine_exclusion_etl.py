"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_exclusion_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine exclusion reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_exclusion_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine exclusion rows for one vessel name and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_open: %d rows', len(frame))
    return frame


def load_marine_exclusion_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine exclusion rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_period: %d rows', len(frame))
    return frame


def load_marine_exclusion_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine exclusion rows for one sum insured and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_period_2: %d rows', len(frame))
    return frame


def load_marine_exclusion_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine exclusion rows for one sum insured and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_daily: %d rows', len(frame))
    return frame


def load_marine_exclusion_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine exclusion rows for one vessel name and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_marine_exclusion_period_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine exclusion rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_period_3: %d rows', len(frame))
    return frame


def is_marine_exclusion_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine exclusion posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_exclusion_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine exclusion rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_open_2: %d rows', len(frame))
    return frame


def load_marine_exclusion_open_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the marine exclusion rows for one created ts and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE created_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_open_3: %d rows', len(frame))
    return frame


def load_marine_exclusion_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the marine exclusion rows for one created ts and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE created_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_delta: %d rows', len(frame))
    return frame


def load_marine_exclusion_open_4(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine exclusion rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_open_4: %d rows', len(frame))
    return frame


def load_marine_exclusion_open_5(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine exclusion rows for one effective date and tidy the column types."""
    query = (
        "SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code "
        "FROM qnm.marine_exclusion WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_exclusion_open_5: %d rows', len(frame))
    return frame


