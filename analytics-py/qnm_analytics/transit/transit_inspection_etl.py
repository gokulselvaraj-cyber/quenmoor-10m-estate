"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_inspection_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit inspection rows for one contact email and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_open: %d rows', len(frame))
    return frame


def load_transit_inspection_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the transit inspection rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE port_of_discharge = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_delta: %d rows', len(frame))
    return frame


def load_transit_inspection_period(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit inspection rows for one transit ref and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_period: %d rows', len(frame))
    return frame


def is_transit_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit inspection archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_inspection_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit inspection archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_inspection_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_inspection_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the transit inspection rows for one line count and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_period_2: %d rows', len(frame))
    return frame


def load_transit_inspection_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit inspection rows for one broker ref and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_daily: %d rows', len(frame))
    return frame


def load_transit_inspection_period_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the transit inspection rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE port_of_discharge = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_period_3: %d rows', len(frame))
    return frame


def is_transit_inspection_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit inspection re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_inspection_daily_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email "
        "FROM qnm.transit_inspection WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_inspection_daily_2: %d rows', len(frame))
    return frame


