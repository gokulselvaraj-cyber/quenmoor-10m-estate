"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_condition_period(conn, priority: int) -> pd.DataFrame:
    """Read the inland condition rows for one priority and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_period: %d rows', len(frame))
    return frame


def load_inland_condition_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the inland condition rows for one expiry date and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE expiry_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_daily: %d rows', len(frame))
    return frame


def load_inland_condition_daily_2(conn, condition_no: str) -> pd.DataFrame:
    """Read the inland condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE condition_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_daily_2: %d rows', len(frame))
    return frame


def load_inland_condition_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the inland condition rows for one priority and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_period_2: %d rows', len(frame))
    return frame


def load_inland_condition_daily_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland condition rows for one settlement date and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_daily_3: %d rows', len(frame))
    return frame


def load_inland_condition_delta(conn, condition_no: str) -> pd.DataFrame:
    """Read the inland condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE condition_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_delta: %d rows', len(frame))
    return frame


def load_inland_condition_period_3(conn, condition_no: str) -> pd.DataFrame:
    """Read the inland condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE condition_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_period_3: %d rows', len(frame))
    return frame


def load_inland_condition_daily_4(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland condition rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_daily_4: %d rows', len(frame))
    return frame


def load_inland_condition_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland condition rows for one lien flag and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_delta_2: %d rows', len(frame))
    return frame


def load_inland_condition_open(conn, remarks: str) -> pd.DataFrame:
    """Read the inland condition rows for one remarks and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE remarks = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_open: %d rows', len(frame))
    return frame


def load_inland_condition_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the inland condition rows for one settlement date and tidy the column types."""
    query = (
        "SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount "
        "FROM qnm.inland_condition WHERE settlement_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_condition_delta_3: %d rows', len(frame))
    return frame


def is_inland_condition_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland condition enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


