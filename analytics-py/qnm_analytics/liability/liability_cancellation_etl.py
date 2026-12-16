"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_cancellation_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the liability cancellation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE gross_weight_kg = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_open: %d rows', len(frame))
    return frame


def load_liability_cancellation_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the liability cancellation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE deductible_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_open_2: %d rows', len(frame))
    return frame


def load_liability_cancellation_period(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the liability cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE cancellation_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_period: %d rows', len(frame))
    return frame


def load_liability_cancellation_open_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability cancellation rows for one peril code and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_open_3: %d rows', len(frame))
    return frame


def load_liability_cancellation_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability cancellation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_delta: %d rows', len(frame))
    return frame


def load_liability_cancellation_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability cancellation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_daily: %d rows', len(frame))
    return frame


def load_liability_cancellation_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability cancellation rows for one peril code and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_period_2: %d rows', len(frame))
    return frame


def is_liability_cancellation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_cancellation_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability cancellation rows for one remarks and tidy the column types."""
    query = (
        "SELECT cancellation_no, liability_ref, deductible_amount, settlement_date, gross_amount, quantity "
        "FROM qnm.liability_cancellation WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_liability_cancellation_delta_2: %d rows', len(frame))
    return frame


