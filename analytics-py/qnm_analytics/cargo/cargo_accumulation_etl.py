"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_accumulation_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the cargo accumulation rows for one port of loading and tidy the column types."""
    query = (
        "SELECT accumulation_no, cargo_ref, sum_insured, deductible_amount, port_of_loading, gross_weight_kg "
        "FROM qnm.cargo_accumulation WHERE port_of_loading = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_accumulation_open: %d rows', len(frame))
    return frame


def load_cargo_accumulation_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo accumulation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT accumulation_no, cargo_ref, sum_insured, deductible_amount, port_of_loading, gross_weight_kg "
        "FROM qnm.cargo_accumulation WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_accumulation_daily: %d rows', len(frame))
    return frame


def is_cargo_accumulation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo accumulation loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_accumulation_open_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo accumulation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT accumulation_no, cargo_ref, sum_insured, deductible_amount, port_of_loading, gross_weight_kg "
        "FROM qnm.cargo_accumulation WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_accumulation_open_2: %d rows', len(frame))
    return frame


def is_cargo_accumulation_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo accumulation posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


