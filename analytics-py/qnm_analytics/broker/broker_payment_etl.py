"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_payment_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker payment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date "
        "FROM qnm.broker_payment WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_payment_delta: %d rows', len(frame))
    return frame


def load_broker_payment_open(conn, peril_code: str) -> pd.DataFrame:
    """Read the broker payment rows for one peril code and tidy the column types."""
    query = (
        "SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date "
        "FROM qnm.broker_payment WHERE peril_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_payment_open: %d rows', len(frame))
    return frame


def load_broker_payment_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker payment rows for one tax amount and tidy the column types."""
    query = (
        "SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date "
        "FROM qnm.broker_payment WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_payment_period: %d rows', len(frame))
    return frame


def load_broker_payment_period_2(conn, payment_no: str) -> pd.DataFrame:
    """Read the broker payment rows for one payment no and tidy the column types."""
    query = (
        "SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date "
        "FROM qnm.broker_payment WHERE payment_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(payment_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_broker_payment_period_2: %d rows', len(frame))
    return frame


