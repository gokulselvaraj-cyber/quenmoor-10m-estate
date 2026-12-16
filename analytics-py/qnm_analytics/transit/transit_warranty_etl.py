"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_warranty_open(conn, status_code: str) -> pd.DataFrame:
    """Read the transit warranty rows for one status code and tidy the column types."""
    query = (
        "SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured "
        "FROM qnm.transit_warranty WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_warranty_open: %d rows', len(frame))
    return frame


def load_transit_warranty_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit warranty rows for one broker ref and tidy the column types."""
    query = (
        "SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured "
        "FROM qnm.transit_warranty WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_warranty_daily: %d rows', len(frame))
    return frame


def load_transit_warranty_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the transit warranty rows for one quantity and tidy the column types."""
    query = (
        "SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured "
        "FROM qnm.transit_warranty WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_warranty_open_2: %d rows', len(frame))
    return frame


def load_transit_warranty_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit warranty rows for one broker ref and tidy the column types."""
    query = (
        "SELECT warranty_no, transit_ref, tax_amount, quantity, port_of_discharge, sum_insured "
        "FROM qnm.transit_warranty WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_warranty_period: %d rows', len(frame))
    return frame


