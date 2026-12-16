"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_payment_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine payment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_daily: %d rows', len(frame))
    return frame


def load_marine_payment_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine payment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_delta: %d rows', len(frame))
    return frame


def load_marine_payment_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine payment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_open: %d rows', len(frame))
    return frame


def is_marine_payment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine payment enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_payment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine payment validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_payment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine payment archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_payment_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine payment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_delta_2: %d rows', len(frame))
    return frame


def is_marine_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine payment loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_payment_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine payment rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_open_2: %d rows', len(frame))
    return frame


def load_marine_payment_period(conn, payment_no: str) -> pd.DataFrame:
    """Read the marine payment rows for one payment no and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE payment_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(payment_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_period: %d rows', len(frame))
    return frame


def is_marine_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine payment reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_payment_daily_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine payment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_daily_2: %d rows', len(frame))
    return frame


def load_marine_payment_daily_3(conn, status_code: str) -> pd.DataFrame:
    """Read the marine payment rows for one status code and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_daily_3: %d rows', len(frame))
    return frame


def load_marine_payment_daily_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine payment rows for one updated ts and tidy the column types."""
    query = (
        "SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code "
        "FROM qnm.marine_payment WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_payment_daily_4: %d rows', len(frame))
    return frame


