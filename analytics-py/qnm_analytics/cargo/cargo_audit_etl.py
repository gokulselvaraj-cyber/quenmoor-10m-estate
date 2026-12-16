"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_audit_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo audit screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_audit_open(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_open: %d rows', len(frame))
    return frame


def is_cargo_audit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo audit archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_audit_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the cargo audit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE reserve_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_period: %d rows', len(frame))
    return frame


def is_cargo_audit_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo audit enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_audit_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo audit flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_audit_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo audit rows for one effective date and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_period_2: %d rows', len(frame))
    return frame


def load_cargo_audit_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_daily: %d rows', len(frame))
    return frame


def load_cargo_audit_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_open_2: %d rows', len(frame))
    return frame


def load_cargo_audit_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo audit rows for one approved flag and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_daily_2: %d rows', len(frame))
    return frame


def load_cargo_audit_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo audit rows for one lien flag and tidy the column types."""
    query = (
        "SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount "
        "FROM qnm.cargo_audit WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_audit_daily_3: %d rows', len(frame))
    return frame


