"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_depot_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability depot rows for one port of loading and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_depot_daily: %d rows', len(frame))
    return frame


def load_liability_depot_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the liability depot rows for one currency code and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE currency_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_liability_depot_period: %d rows', len(frame))
    return frame


def load_liability_depot_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability depot rows for one effective date and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_liability_depot_delta: %d rows', len(frame))
    return frame


def load_liability_depot_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability depot rows for one expiry date and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_liability_depot_period_2: %d rows', len(frame))
    return frame


def load_liability_depot_period_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability depot rows for one liability ref and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_depot_period_3: %d rows', len(frame))
    return frame


def load_liability_depot_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the liability depot rows for one gross amount and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE gross_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_liability_depot_delta_2: %d rows', len(frame))
    return frame


def load_liability_depot_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability depot rows for one port of loading and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_depot_delta_3: %d rows', len(frame))
    return frame


def load_liability_depot_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability depot rows for one port of loading and tidy the column types."""
    query = (
        "SELECT depot_no, liability_ref, contact_email, currency_code, port_of_loading, peril_code "
        "FROM qnm.liability_depot WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_depot_open: %d rows', len(frame))
    return frame


