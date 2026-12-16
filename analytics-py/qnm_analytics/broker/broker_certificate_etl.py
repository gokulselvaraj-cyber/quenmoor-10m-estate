"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_certificate_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker certificate rows for one created ts and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_delta: %d rows', len(frame))
    return frame


def load_broker_certificate_open(conn, remarks: str) -> pd.DataFrame:
    """Read the broker certificate rows for one remarks and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_open: %d rows', len(frame))
    return frame


def load_broker_certificate_open_2(conn, certificate_no: str) -> pd.DataFrame:
    """Read the broker certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE certificate_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_open_2: %d rows', len(frame))
    return frame


def is_broker_certificate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker certificate validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker certificate loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_certificate_period(conn, container_count: int) -> pd.DataFrame:
    """Read the broker certificate rows for one container count and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_period: %d rows', len(frame))
    return frame


def is_broker_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker certificate reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_certificate_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker certificate rows for one broker ref and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_period_2: %d rows', len(frame))
    return frame


def load_broker_certificate_open_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker certificate rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_open_3: %d rows', len(frame))
    return frame


def load_broker_certificate_delta_2(conn, created_by: str) -> pd.DataFrame:
    """Read the broker certificate rows for one created by and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_delta_2: %d rows', len(frame))
    return frame


def load_broker_certificate_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker certificate rows for one lien flag and tidy the column types."""
    query = (
        "SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref "
        "FROM qnm.broker_certificate WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_certificate_delta_3: %d rows', len(frame))
    return frame


