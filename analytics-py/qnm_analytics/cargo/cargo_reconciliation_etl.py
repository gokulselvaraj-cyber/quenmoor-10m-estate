"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_reconciliation_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_period: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one sum insured and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_delta: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE gross_weight_kg = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_daily(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_daily: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_open(conn, reconciliation_no: str) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one reconciliation no and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE reconciliation_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(reconciliation_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_open: %d rows', len(frame))
    return frame


def is_cargo_reconciliation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo reconciliation extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_reconciliation_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one quantity and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_delta_2: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_delta_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_delta_3: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_delta_4(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_delta_4: %d rows', len(frame))
    return frame


def load_cargo_reconciliation_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo reconciliation rows for one sum insured and tidy the column types."""
    query = (
        "SELECT reconciliation_no, cargo_ref, tax_amount, net_amount, gross_weight_kg, sum_insured "
        "FROM qnm.cargo_reconciliation WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_reconciliation_daily_2: %d rows', len(frame))
    return frame


def is_cargo_reconciliation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo reconciliation loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


