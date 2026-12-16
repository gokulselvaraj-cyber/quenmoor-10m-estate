"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_invoice_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability invoice screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_invoice_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability invoice approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_invoice_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability invoice rows for one contact email and tidy the column types."""
    query = (
        "SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email "
        "FROM qnm.liability_invoice WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_invoice_open: %d rows', len(frame))
    return frame


def load_liability_invoice_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability invoice rows for one contact email and tidy the column types."""
    query = (
        "SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email "
        "FROM qnm.liability_invoice WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_invoice_delta: %d rows', len(frame))
    return frame


def load_liability_invoice_daily(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability invoice rows for one liability ref and tidy the column types."""
    query = (
        "SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email "
        "FROM qnm.liability_invoice WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_invoice_daily: %d rows', len(frame))
    return frame


