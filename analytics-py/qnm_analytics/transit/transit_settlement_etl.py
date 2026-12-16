"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_settlement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit settlement extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_settlement_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit settlement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_delta: %d rows', len(frame))
    return frame


def load_transit_settlement_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit settlement rows for one effective date and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_open: %d rows', len(frame))
    return frame


def is_transit_settlement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit settlement loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_settlement_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit settlement rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_daily: %d rows', len(frame))
    return frame


def load_transit_settlement_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit settlement rows for one approved flag and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_delta_2: %d rows', len(frame))
    return frame


def is_transit_settlement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit settlement allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_settlement_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit settlement rows for one priority and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_open_2: %d rows', len(frame))
    return frame


def load_transit_settlement_delta_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit settlement rows for one approved flag and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_delta_3: %d rows', len(frame))
    return frame


def load_transit_settlement_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit settlement rows for one effective date and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_period: %d rows', len(frame))
    return frame


def is_transit_settlement_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit settlement reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_settlement_delta_4(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit settlement rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_delta_4: %d rows', len(frame))
    return frame


def load_transit_settlement_delta_5(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit settlement rows for one transit ref and tidy the column types."""
    query = (
        "SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag "
        "FROM qnm.transit_settlement WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_settlement_delta_5: %d rows', len(frame))
    return frame


