"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_reserve_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance reserve reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_reserve_open(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance reserve rows for one created by and tidy the column types."""
    query = (
        "SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured "
        "FROM qnm.reinsurance_reserve WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_reserve_open: %d rows', len(frame))
    return frame


def load_reinsurance_reserve_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance reserve rows for one created by and tidy the column types."""
    query = (
        "SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured "
        "FROM qnm.reinsurance_reserve WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_reserve_delta: %d rows', len(frame))
    return frame


def load_reinsurance_reserve_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance reserve rows for one approved flag and tidy the column types."""
    query = (
        "SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured "
        "FROM qnm.reinsurance_reserve WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_reserve_daily: %d rows', len(frame))
    return frame


def is_reinsurance_reserve_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reserve approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_reserve_daily_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance reserve rows for one cargo class and tidy the column types."""
    query = (
        "SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured "
        "FROM qnm.reinsurance_reserve WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_reserve_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_reserve_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance reserve rows for one contact email and tidy the column types."""
    query = (
        "SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured "
        "FROM qnm.reinsurance_reserve WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_reserve_delta_2: %d rows', len(frame))
    return frame


