"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_document_period(conn, quantity: int) -> pd.DataFrame:
    """Read the broker document rows for one quantity and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_broker_document_period: %d rows', len(frame))
    return frame


def is_broker_document_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker document recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_document_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker document rows for one gross amount and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_broker_document_daily: %d rows', len(frame))
    return frame


def load_broker_document_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker document rows for one port of loading and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_broker_document_period_2: %d rows', len(frame))
    return frame


def load_broker_document_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the broker document rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE port_of_discharge = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_broker_document_delta: %d rows', len(frame))
    return frame


def load_broker_document_daily_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker document rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_broker_document_daily_2: %d rows', len(frame))
    return frame


def load_broker_document_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker document rows for one peril code and tidy the column types."""
    query = (
        "SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by "
        "FROM qnm.broker_document WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_broker_document_delta_2: %d rows', len(frame))
    return frame


def is_broker_document_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker document validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_document_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker document reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


