"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_invoice_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker invoice rows for one effective date and tidy the column types."""
    query = (
        "SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code "
        "FROM qnm.broker_invoice WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_invoice_daily: %d rows', len(frame))
    return frame


def load_broker_invoice_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker invoice rows for one approved flag and tidy the column types."""
    query = (
        "SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code "
        "FROM qnm.broker_invoice WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_invoice_open: %d rows', len(frame))
    return frame


def load_broker_invoice_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the broker invoice rows for one country code and tidy the column types."""
    query = (
        "SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code "
        "FROM qnm.broker_invoice WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_invoice_daily_2: %d rows', len(frame))
    return frame


def load_broker_invoice_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker invoice rows for one updated ts and tidy the column types."""
    query = (
        "SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code "
        "FROM qnm.broker_invoice WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_invoice_daily_3: %d rows', len(frame))
    return frame


