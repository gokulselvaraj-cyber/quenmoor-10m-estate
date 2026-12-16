"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_hold_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker hold rows for one broker ref and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_period: %d rows', len(frame))
    return frame


def load_broker_hold_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker hold rows for one tax amount and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_daily: %d rows', len(frame))
    return frame


def load_broker_hold_daily_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker hold rows for one gross amount and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_daily_2: %d rows', len(frame))
    return frame


def load_broker_hold_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker hold rows for one broker ref and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_delta: %d rows', len(frame))
    return frame


def load_broker_hold_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the broker hold rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE voyage_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_daily_3: %d rows', len(frame))
    return frame


def load_broker_hold_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker hold rows for one gross amount and tidy the column types."""
    query = (
        "SELECT hold_no, broker_ref, tax_amount, voyage_ref, gross_amount, country_code "
        "FROM qnm.broker_hold WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_hold_delta_2: %d rows', len(frame))
    return frame


