"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_tariff_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage tariff screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_tariff_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_storage_tariff_delta: %d rows', len(frame))
    return frame


def load_storage_tariff_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage tariff rows for one approved flag and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_storage_tariff_open: %d rows', len(frame))
    return frame


def is_storage_tariff_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage tariff reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_tariff_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage tariff screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_tariff_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage tariff approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_tariff_daily(conn, tariff_no: str) -> pd.DataFrame:
    """Read the storage tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE tariff_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    log.info('load_storage_tariff_daily: %d rows', len(frame))
    return frame


def load_storage_tariff_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage tariff rows for one cargo class and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_storage_tariff_open_2: %d rows', len(frame))
    return frame


def load_storage_tariff_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage tariff rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_storage_tariff_delta_2: %d rows', len(frame))
    return frame


def load_storage_tariff_delta_3(conn, tariff_no: str) -> pd.DataFrame:
    """Read the storage tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE tariff_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    log.info('load_storage_tariff_delta_3: %d rows', len(frame))
    return frame


def is_storage_tariff_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage tariff extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_tariff_daily_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage tariff rows for one cargo class and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_storage_tariff_daily_2: %d rows', len(frame))
    return frame


def load_storage_tariff_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage tariff rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref "
        "FROM qnm.storage_tariff WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_storage_tariff_daily_3: %d rows', len(frame))
    return frame


def is_storage_tariff_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage tariff reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_tariff_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage tariff reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


