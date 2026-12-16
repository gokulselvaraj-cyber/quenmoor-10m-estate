"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_premium_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker premium rows for one cargo class and tidy the column types."""
    query = (
        "SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name "
        "FROM qnm.broker_premium WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_broker_premium_delta: %d rows', len(frame))
    return frame


def load_broker_premium_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker premium rows for one created ts and tidy the column types."""
    query = (
        "SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name "
        "FROM qnm.broker_premium WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_broker_premium_period: %d rows', len(frame))
    return frame


def load_broker_premium_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker premium rows for one lien flag and tidy the column types."""
    query = (
        "SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name "
        "FROM qnm.broker_premium WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_broker_premium_daily: %d rows', len(frame))
    return frame


def load_broker_premium_period_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker premium rows for one peril code and tidy the column types."""
    query = (
        "SELECT premium_no, broker_ref, peril_code, created_by, priority, insured_name "
        "FROM qnm.broker_premium WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_broker_premium_period_2: %d rows', len(frame))
    return frame


