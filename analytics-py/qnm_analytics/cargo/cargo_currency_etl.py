"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_currency_period(conn, currency_no: str) -> pd.DataFrame:
    """Read the cargo currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE currency_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_period: %d rows', len(frame))
    return frame


def load_cargo_currency_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo currency rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_period_2: %d rows', len(frame))
    return frame


def load_cargo_currency_period_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo currency rows for one sum insured and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_period_3: %d rows', len(frame))
    return frame


def is_cargo_currency_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_currency_daily(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo currency rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_daily: %d rows', len(frame))
    return frame


def is_cargo_currency_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo currency reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_currency_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo currency rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_daily_2: %d rows', len(frame))
    return frame


def load_cargo_currency_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo currency rows for one tax amount and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_delta: %d rows', len(frame))
    return frame


def load_cargo_currency_period_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo currency rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_period_4: %d rows', len(frame))
    return frame


def is_cargo_currency_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo currency flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_currency_period_5(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo currency rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code "
        "FROM qnm.cargo_currency WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_currency_period_5: %d rows', len(frame))
    return frame


