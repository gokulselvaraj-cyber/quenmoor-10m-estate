"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_route_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance route rows for one vessel name and tidy the column types."""
    query = (
        "SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag "
        "FROM qnm.reinsurance_route WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_route_period: %d rows', len(frame))
    return frame


def load_reinsurance_route_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance route rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag "
        "FROM qnm.reinsurance_route WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_route_daily: %d rows', len(frame))
    return frame


def load_reinsurance_route_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance route rows for one remarks and tidy the column types."""
    query = (
        "SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag "
        "FROM qnm.reinsurance_route WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_route_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_route_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance route reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_route_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance route rows for one quantity and tidy the column types."""
    query = (
        "SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag "
        "FROM qnm.reinsurance_route WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_route_period_3: %d rows', len(frame))
    return frame


def load_reinsurance_route_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance route rows for one rate pct and tidy the column types."""
    query = (
        "SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag "
        "FROM qnm.reinsurance_route WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_route_open: %d rows', len(frame))
    return frame


def is_reinsurance_route_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance route allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


