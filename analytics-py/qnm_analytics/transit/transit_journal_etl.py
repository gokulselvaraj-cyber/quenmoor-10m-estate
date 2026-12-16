"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_journal_daily(conn, journal_no: str) -> pd.DataFrame:
    """Read the transit journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts "
        "FROM qnm.transit_journal WHERE journal_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_journal_daily: %d rows', len(frame))
    return frame


def load_transit_journal_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit journal rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts "
        "FROM qnm.transit_journal WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_journal_period: %d rows', len(frame))
    return frame


def load_transit_journal_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit journal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts "
        "FROM qnm.transit_journal WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_journal_period_2: %d rows', len(frame))
    return frame


def load_transit_journal_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit journal rows for one settlement date and tidy the column types."""
    query = (
        "SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts "
        "FROM qnm.transit_journal WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_journal_open: %d rows', len(frame))
    return frame


