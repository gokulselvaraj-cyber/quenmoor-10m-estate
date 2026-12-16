"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_inspection_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore inspection rows for one port of loading and tidy the column types."""
    query = (
        "SELECT inspection_no, offshore_ref, status_code, line_count, port_of_loading, country_code "
        "FROM qnm.offshore_inspection WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_offshore_inspection_delta: %d rows', len(frame))
    return frame


def load_offshore_inspection_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore inspection rows for one insured name and tidy the column types."""
    query = (
        "SELECT inspection_no, offshore_ref, status_code, line_count, port_of_loading, country_code "
        "FROM qnm.offshore_inspection WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_offshore_inspection_delta_2: %d rows', len(frame))
    return frame


def load_offshore_inspection_delta_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore inspection rows for one port of loading and tidy the column types."""
    query = (
        "SELECT inspection_no, offshore_ref, status_code, line_count, port_of_loading, country_code "
        "FROM qnm.offshore_inspection WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_offshore_inspection_delta_3: %d rows', len(frame))
    return frame


def load_offshore_inspection_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore inspection rows for one net amount and tidy the column types."""
    query = (
        "SELECT inspection_no, offshore_ref, status_code, line_count, port_of_loading, country_code "
        "FROM qnm.offshore_inspection WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_offshore_inspection_open: %d rows', len(frame))
    return frame


def is_offshore_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore inspection screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


