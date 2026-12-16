"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_manifest_daily(conn, manifest_no: str) -> pd.DataFrame:
    """Read the storage manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE manifest_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_daily: %d rows', len(frame))
    return frame


def load_storage_manifest_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage manifest rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_delta: %d rows', len(frame))
    return frame


def is_storage_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage manifest flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_manifest_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the storage manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE country_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_daily_2: %d rows', len(frame))
    return frame


def load_storage_manifest_daily_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_daily_3: %d rows', len(frame))
    return frame


def load_storage_manifest_delta_2(conn, created_by: str) -> pd.DataFrame:
    """Read the storage manifest rows for one created by and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_delta_2: %d rows', len(frame))
    return frame


def is_storage_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage manifest posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_manifest_open(conn, created_by: str) -> pd.DataFrame:
    """Read the storage manifest rows for one created by and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_open: %d rows', len(frame))
    return frame


def load_storage_manifest_daily_4(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage manifest rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_daily_4: %d rows', len(frame))
    return frame


def load_storage_manifest_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage manifest rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_delta_3: %d rows', len(frame))
    return frame


def load_storage_manifest_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_period: %d rows', len(frame))
    return frame


def load_storage_manifest_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage manifest rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount "
        "FROM qnm.storage_manifest WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_manifest_open_2: %d rows', len(frame))
    return frame


def is_storage_manifest_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage manifest screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage manifest approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


