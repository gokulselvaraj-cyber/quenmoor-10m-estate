"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_limit_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland limit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date "
        "FROM qnm.inland_limit WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_limit_daily: %d rows', len(frame))
    return frame


def load_inland_limit_open(conn, priority: int) -> pd.DataFrame:
    """Read the inland limit rows for one priority and tidy the column types."""
    query = (
        "SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date "
        "FROM qnm.inland_limit WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_limit_open: %d rows', len(frame))
    return frame


def load_inland_limit_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland limit rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date "
        "FROM qnm.inland_limit WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_limit_daily_2: %d rows', len(frame))
    return frame


def load_inland_limit_daily_3(conn, status_code: str) -> pd.DataFrame:
    """Read the inland limit rows for one status code and tidy the column types."""
    query = (
        "SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date "
        "FROM qnm.inland_limit WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_limit_daily_3: %d rows', len(frame))
    return frame


def load_inland_limit_daily_4(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland limit rows for one inland ref and tidy the column types."""
    query = (
        "SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date "
        "FROM qnm.inland_limit WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_limit_daily_4: %d rows', len(frame))
    return frame


