"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_commission_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland commission validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_commission_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland commission rows for one settlement date and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_open: %d rows', len(frame))
    return frame


def is_inland_commission_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland commission flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_commission_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland commission rows for one port of loading and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_period: %d rows', len(frame))
    return frame


def load_inland_commission_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland commission rows for one settlement date and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_daily: %d rows', len(frame))
    return frame


def load_inland_commission_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland commission rows for one settlement date and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_delta: %d rows', len(frame))
    return frame


def is_inland_commission_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland commission enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_commission_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland commission rows for one vessel name and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_period_2: %d rows', len(frame))
    return frame


def load_inland_commission_daily_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland commission rows for one inland ref and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_daily_2: %d rows', len(frame))
    return frame


def is_inland_commission_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland commission re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_commission_period_3(conn, remarks: str) -> pd.DataFrame:
    """Read the inland commission rows for one remarks and tidy the column types."""
    query = (
        "SELECT commission_no, inland_ref, voyage_ref, expiry_date, remarks, lien_flag "
        "FROM qnm.inland_commission WHERE remarks = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_commission_period_3: %d rows', len(frame))
    return frame


