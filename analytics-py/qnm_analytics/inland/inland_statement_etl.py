"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_statement_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland statement rows for one lien flag and tidy the column types."""
    query = (
        "SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code "
        "FROM qnm.inland_statement WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_statement_daily: %d rows', len(frame))
    return frame


def load_inland_statement_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland statement rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code "
        "FROM qnm.inland_statement WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_statement_daily_2: %d rows', len(frame))
    return frame


def load_inland_statement_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland statement rows for one settlement date and tidy the column types."""
    query = (
        "SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code "
        "FROM qnm.inland_statement WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_inland_statement_open: %d rows', len(frame))
    return frame


