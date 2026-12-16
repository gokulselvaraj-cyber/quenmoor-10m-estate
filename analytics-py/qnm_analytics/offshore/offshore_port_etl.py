"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_port_delta(conn, port_no: str) -> pd.DataFrame:
    """Read the offshore port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE port_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_delta: %d rows', len(frame))
    return frame


def load_offshore_port_open(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore port rows for one gross amount and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_open: %d rows', len(frame))
    return frame


def load_offshore_port_period(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore port rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_period: %d rows', len(frame))
    return frame


def is_offshore_port_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore port enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_port_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore port rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_delta_2: %d rows', len(frame))
    return frame


def load_offshore_port_delta_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_delta_3: %d rows', len(frame))
    return frame


def load_offshore_port_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore port rows for one net amount and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_period_2: %d rows', len(frame))
    return frame


def load_offshore_port_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_daily: %d rows', len(frame))
    return frame


def load_offshore_port_daily_2(conn, port_no: str) -> pd.DataFrame:
    """Read the offshore port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE port_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_daily_2: %d rows', len(frame))
    return frame


def load_offshore_port_open_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore port rows for one gross amount and tidy the column types."""
    query = (
        "SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts "
        "FROM qnm.offshore_port WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_port_open_2: %d rows', len(frame))
    return frame


