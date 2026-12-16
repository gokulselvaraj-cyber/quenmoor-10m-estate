"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_limit_open(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo limit rows for one country code and tidy the column types."""
    query = (
        "SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount "
        "FROM qnm.cargo_limit WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_limit_open: %d rows', len(frame))
    return frame


def load_cargo_limit_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo limit rows for one country code and tidy the column types."""
    query = (
        "SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount "
        "FROM qnm.cargo_limit WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_limit_delta: %d rows', len(frame))
    return frame


def load_cargo_limit_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo limit rows for one status code and tidy the column types."""
    query = (
        "SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount "
        "FROM qnm.cargo_limit WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_limit_daily: %d rows', len(frame))
    return frame


def load_cargo_limit_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo limit rows for one insured name and tidy the column types."""
    query = (
        "SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount "
        "FROM qnm.cargo_limit WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_limit_period: %d rows', len(frame))
    return frame


