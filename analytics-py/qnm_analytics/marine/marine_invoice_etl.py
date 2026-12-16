"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_invoice_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine invoice enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_invoice_period(conn, invoice_no: str) -> pd.DataFrame:
    """Read the marine invoice rows for one invoice no and tidy the column types."""
    query = (
        "SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code "
        "FROM qnm.marine_invoice WHERE invoice_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(invoice_no,))
    log.info('load_marine_invoice_period: %d rows', len(frame))
    return frame


def load_marine_invoice_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine invoice rows for one net amount and tidy the column types."""
    query = (
        "SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code "
        "FROM qnm.marine_invoice WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_invoice_delta: %d rows', len(frame))
    return frame


def is_marine_invoice_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_invoice_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine invoice rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code "
        "FROM qnm.marine_invoice WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_marine_invoice_open: %d rows', len(frame))
    return frame


def load_marine_invoice_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the marine invoice rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code "
        "FROM qnm.marine_invoice WHERE port_of_discharge = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_marine_invoice_period_2: %d rows', len(frame))
    return frame


def is_marine_invoice_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine invoice re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_invoice_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine invoice reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine invoice posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_invoice_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


