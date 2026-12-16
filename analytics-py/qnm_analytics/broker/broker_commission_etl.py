"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_commission_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker commission reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_commission_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker commission rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority "
        "FROM qnm.broker_commission WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_commission_daily: %d rows', len(frame))
    return frame


def load_broker_commission_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker commission rows for one cargo class and tidy the column types."""
    query = (
        "SELECT commission_no, broker_ref, reserve_amount, country_code, port_of_discharge, priority "
        "FROM qnm.broker_commission WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_commission_delta: %d rows', len(frame))
    return frame


def is_broker_commission_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker commission posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


