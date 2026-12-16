"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_shipment_period(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo shipment rows for one container count and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_period: %d rows', len(frame))
    return frame


def load_cargo_shipment_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one remarks and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_delta: %d rows', len(frame))
    return frame


def is_cargo_shipment_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo shipment reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_shipment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo shipment enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_shipment_open(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one created by and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_open: %d rows', len(frame))
    return frame


def load_cargo_shipment_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_daily: %d rows', len(frame))
    return frame


def load_cargo_shipment_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the cargo shipment rows for one priority and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_period_2: %d rows', len(frame))
    return frame


def is_cargo_shipment_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo shipment screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_shipment_delta_2(conn, shipment_no: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE shipment_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_delta_2: %d rows', len(frame))
    return frame


def load_cargo_shipment_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo shipment rows for one container count and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_open_2: %d rows', len(frame))
    return frame


def load_cargo_shipment_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one remarks and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_daily_2: %d rows', len(frame))
    return frame


def is_cargo_shipment_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo shipment recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_shipment_delta_3(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one created by and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_delta_3: %d rows', len(frame))
    return frame


def load_cargo_shipment_delta_4(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_delta_4: %d rows', len(frame))
    return frame


def load_cargo_shipment_period_3(conn, shipment_no: str) -> pd.DataFrame:
    """Read the cargo shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count "
        "FROM qnm.cargo_shipment WHERE shipment_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_shipment_period_3: %d rows', len(frame))
    return frame


