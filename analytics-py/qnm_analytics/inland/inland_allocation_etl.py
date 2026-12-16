"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_allocation_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland allocation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_daily: %d rows', len(frame))
    return frame


def load_inland_allocation_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland allocation rows for one effective date and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_open: %d rows', len(frame))
    return frame


def is_inland_allocation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland allocation validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_allocation_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland allocation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_open_2: %d rows', len(frame))
    return frame


def load_inland_allocation_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland allocation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_daily_2: %d rows', len(frame))
    return frame


def load_inland_allocation_open_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland allocation rows for one net amount and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_open_3: %d rows', len(frame))
    return frame


def is_inland_allocation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland allocation posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_allocation_open_4(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland allocation rows for one inland ref and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_open_4: %d rows', len(frame))
    return frame


def load_inland_allocation_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland allocation rows for one effective date and tidy the column types."""
    query = (
        "SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag "
        "FROM qnm.inland_allocation WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_allocation_period: %d rows', len(frame))
    return frame


