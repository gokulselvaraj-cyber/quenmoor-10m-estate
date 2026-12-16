"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_voyage_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo voyage rows for one settlement date and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_period: %d rows', len(frame))
    return frame


def is_cargo_voyage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo voyage reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_voyage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo voyage extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_voyage_period_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo voyage rows for one approved flag and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_period_2: %d rows', len(frame))
    return frame


def load_cargo_voyage_delta(conn, voyage_no: str) -> pd.DataFrame:
    """Read the cargo voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE voyage_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_delta: %d rows', len(frame))
    return frame


def is_cargo_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo voyage screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_voyage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo voyage posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_voyage_open(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo voyage rows for one created by and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_open: %d rows', len(frame))
    return frame


def is_cargo_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo voyage enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_voyage_period_3(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo voyage rows for one remarks and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_period_3: %d rows', len(frame))
    return frame


def is_cargo_voyage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo voyage loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_voyage_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo voyage rows for one approved flag and tidy the column types."""
    query = (
        "SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count "
        "FROM qnm.cargo_voyage WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_voyage_delta_2: %d rows', len(frame))
    return frame


