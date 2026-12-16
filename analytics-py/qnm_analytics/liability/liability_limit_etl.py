"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_limit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability limit reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_limit_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability limit rows for one currency code and tidy the column types."""
    query = (
        "SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code "
        "FROM qnm.liability_limit WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_limit_period: %d rows', len(frame))
    return frame


def load_liability_limit_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability limit rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code "
        "FROM qnm.liability_limit WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_liability_limit_delta: %d rows', len(frame))
    return frame


def is_liability_limit_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability limit screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_limit_period_2(conn, limit_no: str) -> pd.DataFrame:
    """Read the liability limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code "
        "FROM qnm.liability_limit WHERE limit_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    log.info('load_liability_limit_period_2: %d rows', len(frame))
    return frame


