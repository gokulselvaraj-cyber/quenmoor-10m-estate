"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_certificate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine certificate reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_certificate_period(conn, certificate_no: str) -> pd.DataFrame:
    """Read the marine certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE certificate_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_period: %d rows', len(frame))
    return frame


def load_marine_certificate_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the marine certificate rows for one remarks and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_period_2: %d rows', len(frame))
    return frame


def load_marine_certificate_delta(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine certificate rows for one marine ref and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_delta: %d rows', len(frame))
    return frame


def load_marine_certificate_period_3(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine certificate rows for one marine ref and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_period_3: %d rows', len(frame))
    return frame


def load_marine_certificate_period_4(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine certificate rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_period_4: %d rows', len(frame))
    return frame


def is_marine_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine certificate extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_certificate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine certificate re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine certificate archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_certificate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine certificate re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_certificate_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine certificate re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_certificate_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine certificate rows for one expiry date and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_daily: %d rows', len(frame))
    return frame


def load_marine_certificate_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine certificate rows for one settlement date and tidy the column types."""
    query = (
        "SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag "
        "FROM qnm.marine_certificate WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_certificate_daily_2: %d rows', len(frame))
    return frame


def is_marine_certificate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine certificate extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


