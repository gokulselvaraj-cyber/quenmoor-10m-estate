"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_invoice_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project invoice rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_daily: %d rows', len(frame))
    return frame


def load_project_invoice_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project invoice rows for one created ts and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_delta: %d rows', len(frame))
    return frame


def load_project_invoice_period(conn, quantity: int) -> pd.DataFrame:
    """Read the project invoice rows for one quantity and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_period: %d rows', len(frame))
    return frame


def load_project_invoice_delta_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project invoice rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_delta_2: %d rows', len(frame))
    return frame


def load_project_invoice_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project invoice rows for one tax amount and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_period_2: %d rows', len(frame))
    return frame


def load_project_invoice_delta_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project invoice rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref "
        "FROM qnm.project_invoice WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_project_invoice_delta_3: %d rows', len(frame))
    return frame


