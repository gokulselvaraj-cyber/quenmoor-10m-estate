"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_peril_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo peril extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_peril_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo peril reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_peril_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo peril reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_peril_open(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo peril rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_open: %d rows', len(frame))
    return frame


def load_cargo_peril_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo peril rows for one line count and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_delta: %d rows', len(frame))
    return frame


def load_cargo_peril_delta_2(conn, peril_no: str) -> pd.DataFrame:
    """Read the cargo peril rows for one peril no and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE peril_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_delta_2: %d rows', len(frame))
    return frame


def is_cargo_peril_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo peril flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_peril_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_open_2: %d rows', len(frame))
    return frame


def is_cargo_peril_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo peril recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_peril_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo peril posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_peril_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo peril rows for one status code and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_daily: %d rows', len(frame))
    return frame


def load_cargo_peril_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the cargo peril rows for one port of loading and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE port_of_loading = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_period: %d rows', len(frame))
    return frame


def is_cargo_peril_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo peril recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_peril_delta_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo peril rows for one insured name and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_delta_3: %d rows', len(frame))
    return frame


def load_cargo_peril_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo peril rows for one line count and tidy the column types."""
    query = (
        "SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg "
        "FROM qnm.cargo_peril WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_peril_open_3: %d rows', len(frame))
    return frame


