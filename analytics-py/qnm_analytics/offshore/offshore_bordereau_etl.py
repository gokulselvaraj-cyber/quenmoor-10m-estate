"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_bordereau_daily(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the offshore bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount "
        "FROM qnm.offshore_bordereau WHERE bordereau_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_bordereau_daily: %d rows', len(frame))
    return frame


def is_offshore_bordereau_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore bordereau allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_bordereau_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount "
        "FROM qnm.offshore_bordereau WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_bordereau_period: %d rows', len(frame))
    return frame


def load_offshore_bordereau_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount "
        "FROM qnm.offshore_bordereau WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_bordereau_period_2: %d rows', len(frame))
    return frame


def load_offshore_bordereau_daily_2(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the offshore bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount "
        "FROM qnm.offshore_bordereau WHERE bordereau_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_bordereau_daily_2: %d rows', len(frame))
    return frame


def is_offshore_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore bordereau reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_bordereau_delta(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the offshore bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount "
        "FROM qnm.offshore_bordereau WHERE bordereau_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_offshore_bordereau_delta: %d rows', len(frame))
    return frame


