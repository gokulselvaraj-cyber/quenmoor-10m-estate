"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_manifest_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine manifest reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_manifest_open(conn, manifest_no: str) -> pd.DataFrame:
    """Read the marine manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE manifest_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_open: %d rows', len(frame))
    return frame


def is_marine_manifest_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine manifest screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_manifest_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine manifest rows for one settlement date and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_period: %d rows', len(frame))
    return frame


def load_marine_manifest_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine manifest rows for one lien flag and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_open_2: %d rows', len(frame))
    return frame


def load_marine_manifest_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine manifest rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_daily: %d rows', len(frame))
    return frame


def is_marine_manifest_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine manifest approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_manifest_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine manifest rows for one lien flag and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_daily_2: %d rows', len(frame))
    return frame


def load_marine_manifest_open_3(conn, manifest_no: str) -> pd.DataFrame:
    """Read the marine manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, marine_ref, settlement_date, remarks, broker_ref, cargo_class "
        "FROM qnm.marine_manifest WHERE manifest_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_manifest_open_3: %d rows', len(frame))
    return frame


