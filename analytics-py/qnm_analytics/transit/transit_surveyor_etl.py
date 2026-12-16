"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_surveyor_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the transit surveyor rows for one country code and tidy the column types."""
    query = (
        "SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag "
        "FROM qnm.transit_surveyor WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_transit_surveyor_daily: %d rows', len(frame))
    return frame


def load_transit_surveyor_open(conn, country_code: str) -> pd.DataFrame:
    """Read the transit surveyor rows for one country code and tidy the column types."""
    query = (
        "SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag "
        "FROM qnm.transit_surveyor WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_transit_surveyor_open: %d rows', len(frame))
    return frame


def load_transit_surveyor_delta(conn, surveyor_no: str) -> pd.DataFrame:
    """Read the transit surveyor rows for one surveyor no and tidy the column types."""
    query = (
        "SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag "
        "FROM qnm.transit_surveyor WHERE surveyor_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_transit_surveyor_delta: %d rows', len(frame))
    return frame


def load_transit_surveyor_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the transit surveyor rows for one peril code and tidy the column types."""
    query = (
        "SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag "
        "FROM qnm.transit_surveyor WHERE peril_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_transit_surveyor_delta_2: %d rows', len(frame))
    return frame


