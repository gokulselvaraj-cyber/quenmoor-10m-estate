"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_certificate_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one sum insured and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE sum_insured = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_delta: %d rows', len(frame))
    return frame


def load_reinsurance_certificate_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_open: %d rows', len(frame))
    return frame


def load_reinsurance_certificate_open_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one created ts and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_certificate_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance certificate loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_certificate_daily(conn, certificate_no: str) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE certificate_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_daily: %d rows', len(frame))
    return frame


def load_reinsurance_certificate_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE cancelled_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_certificate_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one sum insured and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE sum_insured = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_certificate_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance certificate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts "
        "FROM qnm.reinsurance_certificate WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_certificate_daily_3: %d rows', len(frame))
    return frame


