"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_referral_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage referral posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_referral_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the storage referral rows for one net amount and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE net_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_storage_referral_period: %d rows', len(frame))
    return frame


def is_storage_referral_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage referral reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_referral_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage referral rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_storage_referral_daily: %d rows', len(frame))
    return frame


def load_storage_referral_daily_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage referral rows for one storage ref and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_referral_daily_2: %d rows', len(frame))
    return frame


def load_storage_referral_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the storage referral rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE cancelled_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_storage_referral_period_2: %d rows', len(frame))
    return frame


def is_storage_referral_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage referral loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_referral_open(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage referral rows for one storage ref and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_referral_open: %d rows', len(frame))
    return frame


def load_storage_referral_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage referral rows for one contact email and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_storage_referral_period_3: %d rows', len(frame))
    return frame


def load_storage_referral_daily_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage referral rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_storage_referral_daily_3: %d rows', len(frame))
    return frame


def is_storage_referral_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage referral allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_referral_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage referral enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_referral_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the storage referral rows for one created by and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_storage_referral_delta: %d rows', len(frame))
    return frame


def load_storage_referral_daily_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the storage referral rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE cancelled_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_storage_referral_daily_4: %d rows', len(frame))
    return frame


def load_storage_referral_daily_5(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage referral rows for one insured name and tidy the column types."""
    query = (
        "SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag "
        "FROM qnm.storage_referral WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_storage_referral_daily_5: %d rows', len(frame))
    return frame


