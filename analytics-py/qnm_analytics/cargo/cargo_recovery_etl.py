"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_recovery_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo recovery approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_recovery_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo recovery rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_delta: %d rows', len(frame))
    return frame


def load_cargo_recovery_open(conn, recovery_no: str) -> pd.DataFrame:
    """Read the cargo recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE recovery_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_open: %d rows', len(frame))
    return frame


def is_cargo_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo recovery validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_recovery_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the cargo recovery rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE gross_weight_kg = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_period: %d rows', len(frame))
    return frame


def load_cargo_recovery_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo recovery rows for one expiry date and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_delta_2: %d rows', len(frame))
    return frame


def load_cargo_recovery_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo recovery rows for one cargo class and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_period_2: %d rows', len(frame))
    return frame


def load_cargo_recovery_delta_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo recovery rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured "
        "FROM qnm.cargo_recovery WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_recovery_delta_3: %d rows', len(frame))
    return frame


