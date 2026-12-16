"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_quote_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance quote rows for one expiry date and tidy the column types."""
    query = (
        "SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag "
        "FROM qnm.reinsurance_quote WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_quote_period: %d rows', len(frame))
    return frame


def load_reinsurance_quote_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag "
        "FROM qnm.reinsurance_quote WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_quote_daily: %d rows', len(frame))
    return frame


def is_reinsurance_quote_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance quote enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_quote_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance quote rows for one cargo class and tidy the column types."""
    query = (
        "SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag "
        "FROM qnm.reinsurance_quote WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_quote_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_quote_period_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance quote rows for one effective date and tidy the column types."""
    query = (
        "SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag "
        "FROM qnm.reinsurance_quote WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_quote_period_3: %d rows', len(frame))
    return frame


def is_reinsurance_quote_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance quote archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


