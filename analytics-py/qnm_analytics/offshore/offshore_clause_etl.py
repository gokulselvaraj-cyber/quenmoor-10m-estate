"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_clause_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore clause rows for one gross amount and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_delta: %d rows', len(frame))
    return frame


def load_offshore_clause_delta_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore clause rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_delta_2: %d rows', len(frame))
    return frame


def load_offshore_clause_delta_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the offshore clause rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE gross_weight_kg = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_delta_3: %d rows', len(frame))
    return frame


def load_offshore_clause_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore clause rows for one sum insured and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_daily: %d rows', len(frame))
    return frame


def is_offshore_clause_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore clause allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_clause_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the offshore clause rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE gross_weight_kg = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_daily_2: %d rows', len(frame))
    return frame


def is_offshore_clause_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore clause enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_clause_daily_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore clause rows for one sum insured and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_daily_3: %d rows', len(frame))
    return frame


def load_offshore_clause_daily_4(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore clause rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag "
        "FROM qnm.offshore_clause WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_clause_daily_4: %d rows', len(frame))
    return frame


def is_offshore_clause_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore clause flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


