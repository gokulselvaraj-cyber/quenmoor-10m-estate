"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_surveyor_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one remarks and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_daily: %d rows', len(frame))
    return frame


def load_broker_surveyor_open(conn, country_code: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one country code and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_open: %d rows', len(frame))
    return frame


def load_broker_surveyor_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one remarks and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_delta: %d rows', len(frame))
    return frame


def load_broker_surveyor_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one broker ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_period: %d rows', len(frame))
    return frame


def load_broker_surveyor_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one peril code and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_daily_2: %d rows', len(frame))
    return frame


def load_broker_surveyor_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the broker surveyor rows for one sum insured and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE sum_insured = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_period_2: %d rows', len(frame))
    return frame


def load_broker_surveyor_delta_2(conn, created_by: str) -> pd.DataFrame:
    """Read the broker surveyor rows for one created by and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_delta_2: %d rows', len(frame))
    return frame


def is_broker_surveyor_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker surveyor posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_surveyor_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the broker surveyor rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag "
        "FROM qnm.broker_surveyor WHERE gross_weight_kg = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_broker_surveyor_open_2: %d rows', len(frame))
    return frame


