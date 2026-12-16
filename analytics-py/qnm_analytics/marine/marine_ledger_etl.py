"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine ledger posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_ledger_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the marine ledger rows for one port of loading and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE port_of_loading = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_delta: %d rows', len(frame))
    return frame


def load_marine_ledger_open(conn, created_by: str) -> pd.DataFrame:
    """Read the marine ledger rows for one created by and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE created_by = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_open: %d rows', len(frame))
    return frame


def is_marine_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine ledger reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_ledger_period(conn, status_code: str) -> pd.DataFrame:
    """Read the marine ledger rows for one status code and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_period: %d rows', len(frame))
    return frame


def load_marine_ledger_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine ledger rows for one effective date and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_delta_2: %d rows', len(frame))
    return frame


def is_marine_ledger_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine ledger re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_ledger_delta_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine ledger rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_delta_3: %d rows', len(frame))
    return frame


def load_marine_ledger_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine ledger rows for one sum insured and tidy the column types."""
    query = (
        "SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by "
        "FROM qnm.marine_ledger WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_ledger_period_2: %d rows', len(frame))
    return frame


