"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_binder_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage binder validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_binder_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the storage binder rows for one remarks and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_storage_binder_delta: %d rows', len(frame))
    return frame


def load_storage_binder_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage binder rows for one created ts and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_storage_binder_period: %d rows', len(frame))
    return frame


def is_storage_binder_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage binder recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_binder_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage binder rows for one currency code and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_storage_binder_open: %d rows', len(frame))
    return frame


def load_storage_binder_open_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage binder rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_storage_binder_open_2: %d rows', len(frame))
    return frame


def load_storage_binder_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the storage binder rows for one remarks and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_storage_binder_delta_2: %d rows', len(frame))
    return frame


def load_storage_binder_daily(conn, binder_no: str) -> pd.DataFrame:
    """Read the storage binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE binder_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    log.info('load_storage_binder_daily: %d rows', len(frame))
    return frame


def load_storage_binder_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage binder rows for one lien flag and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_storage_binder_delta_3: %d rows', len(frame))
    return frame


def load_storage_binder_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage binder rows for one vessel name and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_binder_open_3: %d rows', len(frame))
    return frame


def load_storage_binder_delta_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage binder rows for one created ts and tidy the column types."""
    query = (
        "SELECT binder_no, storage_ref, cancelled_flag, peril_code, lien_flag, contact_email "
        "FROM qnm.storage_binder WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_storage_binder_delta_4: %d rows', len(frame))
    return frame


