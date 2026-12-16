"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_exposure_open(conn, exposure_no: str) -> pd.DataFrame:
    """Read the storage exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE exposure_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    log.info('load_storage_exposure_open: %d rows', len(frame))
    return frame


def load_storage_exposure_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage exposure rows for one cargo class and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_storage_exposure_delta: %d rows', len(frame))
    return frame


def is_storage_exposure_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage exposure loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_exposure_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage exposure rows for one contact email and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_storage_exposure_daily: %d rows', len(frame))
    return frame


def load_storage_exposure_period(conn, priority: int) -> pd.DataFrame:
    """Read the storage exposure rows for one priority and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE priority = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_storage_exposure_period: %d rows', len(frame))
    return frame


def load_storage_exposure_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage exposure rows for one effective date and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_storage_exposure_open_2: %d rows', len(frame))
    return frame


def is_storage_exposure_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage exposure reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_exposure_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage exposure rows for one vessel name and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_exposure_period_2: %d rows', len(frame))
    return frame


def load_storage_exposure_delta_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage exposure rows for one storage ref and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_exposure_delta_2: %d rows', len(frame))
    return frame


def load_storage_exposure_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage exposure rows for one insured name and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_storage_exposure_period_3: %d rows', len(frame))
    return frame


def load_storage_exposure_delta_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage exposure rows for one effective date and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_storage_exposure_delta_3: %d rows', len(frame))
    return frame


def is_storage_exposure_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage exposure posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_exposure_delta_4(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage exposure rows for one effective date and tidy the column types."""
    query = (
        "SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority "
        "FROM qnm.storage_exposure WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_storage_exposure_delta_4: %d rows', len(frame))
    return frame


def is_storage_exposure_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage exposure re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


