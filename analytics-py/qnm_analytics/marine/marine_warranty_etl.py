"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_warranty_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine warranty rows for one peril code and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_period: %d rows', len(frame))
    return frame


def load_marine_warranty_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine warranty rows for one settlement date and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_delta: %d rows', len(frame))
    return frame


def is_marine_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine warranty reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_warranty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine warranty approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_warranty_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine warranty rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_period_2: %d rows', len(frame))
    return frame


def load_marine_warranty_period_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine warranty rows for one peril code and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_period_3: %d rows', len(frame))
    return frame


def load_marine_warranty_period_4(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine warranty rows for one cargo class and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_period_4: %d rows', len(frame))
    return frame


def load_marine_warranty_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine warranty rows for one peril code and tidy the column types."""
    query = (
        "SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class "
        "FROM qnm.marine_warranty WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_marine_warranty_open: %d rows', len(frame))
    return frame


