"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_cession_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker cession reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_cession_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker cession reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_cession_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the broker cession rows for one remarks and tidy the column types."""
    query = (
        "SELECT cession_no, broker_ref, deductible_amount, remarks, container_count, updated_ts "
        "FROM qnm.broker_cession WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_cession_delta: %d rows', len(frame))
    return frame


def load_broker_cession_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker cession rows for one effective date and tidy the column types."""
    query = (
        "SELECT cession_no, broker_ref, deductible_amount, remarks, container_count, updated_ts "
        "FROM qnm.broker_cession WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_broker_cession_period: %d rows', len(frame))
    return frame


def is_broker_cession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker cession posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


