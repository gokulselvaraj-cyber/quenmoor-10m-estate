"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_warranty_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the broker warranty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured "
        "FROM qnm.broker_warranty WHERE sum_insured = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_warranty_delta: %d rows', len(frame))
    return frame


def load_broker_warranty_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker warranty rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured "
        "FROM qnm.broker_warranty WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_warranty_period: %d rows', len(frame))
    return frame


def load_broker_warranty_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the broker warranty rows for one sum insured and tidy the column types."""
    query = (
        "SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured "
        "FROM qnm.broker_warranty WHERE sum_insured = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_warranty_daily: %d rows', len(frame))
    return frame


def is_broker_warranty_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_warranty_open(conn, warranty_no: str) -> pd.DataFrame:
    """Read the broker warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured "
        "FROM qnm.broker_warranty WHERE warranty_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_warranty_open: %d rows', len(frame))
    return frame


