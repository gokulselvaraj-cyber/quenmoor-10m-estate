"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_lineslip_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_open: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_period: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one currency code and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE currency_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_daily: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one broker ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_delta: %d rows', len(frame))
    return frame


def is_reinsurance_lineslip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance lineslip recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_lineslip_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one updated ts and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one broker ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_lineslip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance lineslip archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_lineslip_delta_3(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one line count and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_delta_3: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE surveyor_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_lineslip_delta_4(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance lineslip rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, reinsurance_ref, broker_ref, tax_amount, priority, created_ts "
        "FROM qnm.reinsurance_lineslip WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_reinsurance_lineslip_delta_4: %d rows', len(frame))
    return frame


