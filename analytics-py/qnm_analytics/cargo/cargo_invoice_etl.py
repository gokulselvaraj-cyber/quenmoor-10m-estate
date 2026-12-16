"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_invoice_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo invoice reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_invoice_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo invoice recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_invoice_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the cargo invoice rows for one peril code and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE peril_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_delta: %d rows', len(frame))
    return frame


def load_cargo_invoice_delta_2(conn, invoice_no: str) -> pd.DataFrame:
    """Read the cargo invoice rows for one invoice no and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE invoice_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(invoice_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_delta_2: %d rows', len(frame))
    return frame


def load_cargo_invoice_open(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo invoice rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_open: %d rows', len(frame))
    return frame


def load_cargo_invoice_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo invoice rows for one insured name and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_delta_3: %d rows', len(frame))
    return frame


def is_cargo_invoice_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo invoice reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_invoice_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo invoice rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_open_2: %d rows', len(frame))
    return frame


def is_cargo_invoice_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo invoice loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_invoice_open_3(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo invoice rows for one quantity and tidy the column types."""
    query = (
        "SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref "
        "FROM qnm.cargo_invoice WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_invoice_open_3: %d rows', len(frame))
    return frame


