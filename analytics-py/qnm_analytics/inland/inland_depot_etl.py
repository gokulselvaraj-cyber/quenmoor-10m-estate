"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_depot_open(conn, country_code: str) -> pd.DataFrame:
    """Read the inland depot rows for one country code and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_open: %d rows', len(frame))
    return frame


def load_inland_depot_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the inland depot rows for one container count and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_delta: %d rows', len(frame))
    return frame


def load_inland_depot_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland depot rows for one lien flag and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_delta_2: %d rows', len(frame))
    return frame


def is_inland_depot_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland depot flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_depot_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland depot screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_depot_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland depot rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_open_2: %d rows', len(frame))
    return frame


def is_inland_depot_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland depot reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_depot_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland depot rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_open_3: %d rows', len(frame))
    return frame


def is_inland_depot_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland depot flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_depot_delta_3(conn, depot_no: str) -> pd.DataFrame:
    """Read the inland depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE depot_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_delta_3: %d rows', len(frame))
    return frame


def load_inland_depot_period(conn, container_count: int) -> pd.DataFrame:
    """Read the inland depot rows for one container count and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_period: %d rows', len(frame))
    return frame


def load_inland_depot_delta_4(conn, created_by: str) -> pd.DataFrame:
    """Read the inland depot rows for one created by and tidy the column types."""
    query = (
        "SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount "
        "FROM qnm.inland_depot WHERE created_by = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_depot_delta_4: %d rows', len(frame))
    return frame


def is_inland_depot_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland depot reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


