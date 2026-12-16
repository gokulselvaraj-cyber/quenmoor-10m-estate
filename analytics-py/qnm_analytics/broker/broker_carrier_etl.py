"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_carrier_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker carrier rows for one port of loading and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_delta: %d rows', len(frame))
    return frame


def load_broker_carrier_open(conn, created_by: str) -> pd.DataFrame:
    """Read the broker carrier rows for one created by and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_open: %d rows', len(frame))
    return frame


def load_broker_carrier_delta_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker carrier rows for one updated ts and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_delta_2: %d rows', len(frame))
    return frame


def load_broker_carrier_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker carrier rows for one created ts and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_delta_3: %d rows', len(frame))
    return frame


def load_broker_carrier_delta_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker carrier rows for one broker ref and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_delta_4: %d rows', len(frame))
    return frame


def load_broker_carrier_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker carrier rows for one effective date and tidy the column types."""
    query = (
        "SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading "
        "FROM qnm.broker_carrier WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_broker_carrier_daily: %d rows', len(frame))
    return frame


