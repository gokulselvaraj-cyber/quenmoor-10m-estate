"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_allocation_period(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo allocation rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_period: %d rows', len(frame))
    return frame


def load_cargo_allocation_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo allocation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_open: %d rows', len(frame))
    return frame


def load_cargo_allocation_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo allocation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_period_2: %d rows', len(frame))
    return frame


def is_cargo_allocation_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_allocation_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo allocation rows for one net amount and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_open_2: %d rows', len(frame))
    return frame


def is_cargo_allocation_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo allocation extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_allocation_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo allocation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_daily: %d rows', len(frame))
    return frame


def is_cargo_allocation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_allocation_daily_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo allocation rows for one currency code and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_daily_2: %d rows', len(frame))
    return frame


def is_cargo_allocation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_allocation_open_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo allocation rows for one gross amount and tidy the column types."""
    query = (
        "SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag "
        "FROM qnm.cargo_allocation WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_allocation_open_3: %d rows', len(frame))
    return frame


