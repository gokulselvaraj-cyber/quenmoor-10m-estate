"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_invoice_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance invoice rows for one broker ref and tidy the column types."""
    query = (
        "SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code "
        "FROM qnm.reinsurance_invoice WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_reinsurance_invoice_delta: %d rows', len(frame))
    return frame


def load_reinsurance_invoice_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance invoice rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code "
        "FROM qnm.reinsurance_invoice WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_reinsurance_invoice_daily: %d rows', len(frame))
    return frame


def is_reinsurance_invoice_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance invoice allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_invoice_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance invoice rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code "
        "FROM qnm.reinsurance_invoice WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_reinsurance_invoice_period: %d rows', len(frame))
    return frame


def is_reinsurance_invoice_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance invoice enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_invoice_delta_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance invoice rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code "
        "FROM qnm.reinsurance_invoice WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_reinsurance_invoice_delta_2: %d rows', len(frame))
    return frame


