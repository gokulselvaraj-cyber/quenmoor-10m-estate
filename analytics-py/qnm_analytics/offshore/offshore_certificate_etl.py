"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_certificate_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore certificate rows for one rate pct and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_daily: %d rows', len(frame))
    return frame


def load_offshore_certificate_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore certificate rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_open: %d rows', len(frame))
    return frame


def load_offshore_certificate_daily_2(conn, certificate_no: str) -> pd.DataFrame:
    """Read the offshore certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE certificate_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_daily_2: %d rows', len(frame))
    return frame


def load_offshore_certificate_daily_3(conn, certificate_no: str) -> pd.DataFrame:
    """Read the offshore certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE certificate_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_daily_3: %d rows', len(frame))
    return frame


def load_offshore_certificate_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore certificate rows for one created ts and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_open_2: %d rows', len(frame))
    return frame


def load_offshore_certificate_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore certificate rows for one broker ref and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_period: %d rows', len(frame))
    return frame


def load_offshore_certificate_daily_4(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the offshore certificate rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE reserve_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_daily_4: %d rows', len(frame))
    return frame


def is_offshore_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore certificate extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_certificate_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore certificate rows for one broker ref and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_open_3: %d rows', len(frame))
    return frame


def is_offshore_certificate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore certificate reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_certificate_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore certificate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts "
        "FROM qnm.offshore_certificate WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_certificate_delta: %d rows', len(frame))
    return frame


