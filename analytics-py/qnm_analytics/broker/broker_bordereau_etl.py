"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker bordereau enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_bordereau_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker bordereau rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date "
        "FROM qnm.broker_bordereau WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_bordereau_daily: %d rows', len(frame))
    return frame


def load_broker_bordereau_daily_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker bordereau rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date "
        "FROM qnm.broker_bordereau WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_bordereau_daily_2: %d rows', len(frame))
    return frame


def load_broker_bordereau_daily_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker bordereau rows for one broker ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date "
        "FROM qnm.broker_bordereau WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_bordereau_daily_3: %d rows', len(frame))
    return frame


