"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_salvage_period(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_period: %d rows', len(frame))
    return frame


def load_offshore_salvage_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one remarks and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_daily: %d rows', len(frame))
    return frame


def load_offshore_salvage_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the offshore salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE gross_weight_kg = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_delta: %d rows', len(frame))
    return frame


def is_offshore_salvage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore salvage reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_salvage_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one peril code and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_open: %d rows', len(frame))
    return frame


def load_offshore_salvage_daily_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_daily_2: %d rows', len(frame))
    return frame


def load_offshore_salvage_delta_2(conn, salvage_no: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one salvage no and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE salvage_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(salvage_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_delta_2: %d rows', len(frame))
    return frame


def load_offshore_salvage_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore salvage rows for one quantity and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_delta_3: %d rows', len(frame))
    return frame


def load_offshore_salvage_daily_3(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore salvage rows for one remarks and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_daily_3: %d rows', len(frame))
    return frame


def is_offshore_salvage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore salvage flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_salvage_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore salvage rows for one tax amount and tidy the column types."""
    query = (
        "SELECT salvage_no, offshore_ref, quantity, gross_weight_kg, peril_code, voyage_ref "
        "FROM qnm.offshore_salvage WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_salvage_period_2: %d rows', len(frame))
    return frame


