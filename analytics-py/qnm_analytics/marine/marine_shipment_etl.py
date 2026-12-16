"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_shipment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine shipment archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_shipment_period(conn, shipment_no: str) -> pd.DataFrame:
    """Read the marine shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE shipment_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_period: %d rows', len(frame))
    return frame


def load_marine_shipment_delta(conn, shipment_no: str) -> pd.DataFrame:
    """Read the marine shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE shipment_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_delta: %d rows', len(frame))
    return frame


def load_marine_shipment_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine shipment rows for one priority and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_period_2: %d rows', len(frame))
    return frame


def load_marine_shipment_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine shipment rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_open: %d rows', len(frame))
    return frame


def load_marine_shipment_daily(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine shipment rows for one peril code and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_daily: %d rows', len(frame))
    return frame


def is_marine_shipment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine shipment posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_shipment_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_delta_2: %d rows', len(frame))
    return frame


def load_marine_shipment_delta_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine shipment rows for one sum insured and tidy the column types."""
    query = (
        "SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref "
        "FROM qnm.marine_shipment WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_shipment_delta_3: %d rows', len(frame))
    return frame


