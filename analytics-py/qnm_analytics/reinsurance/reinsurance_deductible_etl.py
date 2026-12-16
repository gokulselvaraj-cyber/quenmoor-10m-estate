"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_deductible_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_open: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_period: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_daily: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one approved flag and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_daily_2(conn, deductible_no: str) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE deductible_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_delta(conn, deductible_no: str) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE deductible_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_delta: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one quantity and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_deductible_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance deductible rows for one net amount and tidy the column types."""
    query = (
        "SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code "
        "FROM qnm.reinsurance_deductible WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_deductible_period_3: %d rows', len(frame))
    return frame


