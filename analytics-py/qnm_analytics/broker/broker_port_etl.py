"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_port_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker port rows for one lien flag and tidy the column types."""
    query = (
        "SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount "
        "FROM qnm.broker_port WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_port_daily: %d rows', len(frame))
    return frame


def is_broker_port_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker port recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_port_period(conn, quantity: int) -> pd.DataFrame:
    """Read the broker port rows for one quantity and tidy the column types."""
    query = (
        "SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount "
        "FROM qnm.broker_port WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_port_period: %d rows', len(frame))
    return frame


def load_broker_port_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker port rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount "
        "FROM qnm.broker_port WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_port_period_2: %d rows', len(frame))
    return frame


