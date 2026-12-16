"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_salvage_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_delta: %d rows', len(frame))
    return frame


def load_inland_salvage_daily(conn, salvage_no: str) -> pd.DataFrame:
    """Read the inland salvage rows for one salvage no and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE salvage_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(salvage_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_daily: %d rows', len(frame))
    return frame


def is_inland_salvage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland salvage screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_salvage_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the inland salvage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE cargo_class = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_delta_2: %d rows', len(frame))
    return frame


def load_inland_salvage_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_open: %d rows', len(frame))
    return frame


def load_inland_salvage_open_2(conn, salvage_no: str) -> pd.DataFrame:
    """Read the inland salvage rows for one salvage no and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE salvage_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(salvage_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_open_2: %d rows', len(frame))
    return frame


def load_inland_salvage_delta_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland salvage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_delta_3: %d rows', len(frame))
    return frame


def load_inland_salvage_open_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland salvage rows for one inland ref and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_open_3: %d rows', len(frame))
    return frame


def load_inland_salvage_open_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland salvage rows for one tax amount and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_open_4: %d rows', len(frame))
    return frame


def load_inland_salvage_open_5(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland salvage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_open_5: %d rows', len(frame))
    return frame


def load_inland_salvage_delta_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland salvage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_delta_4: %d rows', len(frame))
    return frame


def load_inland_salvage_delta_5(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland salvage rows for one insured name and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_delta_5: %d rows', len(frame))
    return frame


def is_inland_salvage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland salvage posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_salvage_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland salvage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT salvage_no, inland_ref, status_code, gross_weight_kg, insured_name, approved_flag "
        "FROM qnm.inland_salvage WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_salvage_daily_2: %d rows', len(frame))
    return frame


