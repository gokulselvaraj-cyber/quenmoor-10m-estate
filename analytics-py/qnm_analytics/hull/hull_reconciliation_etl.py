"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_reconciliation_delta(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull reconciliation rows for one hull ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag "
        "FROM qnm.hull_reconciliation WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    log.info('load_hull_reconciliation_delta: %d rows', len(frame))
    return frame


def is_hull_reconciliation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull reconciliation validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_reconciliation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull reconciliation allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_reconciliation_open(conn, status_code: str) -> pd.DataFrame:
    """Read the hull reconciliation rows for one status code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag "
        "FROM qnm.hull_reconciliation WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_hull_reconciliation_open: %d rows', len(frame))
    return frame


def load_hull_reconciliation_delta_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull reconciliation rows for one hull ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag "
        "FROM qnm.hull_reconciliation WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    log.info('load_hull_reconciliation_delta_2: %d rows', len(frame))
    return frame


def load_hull_reconciliation_period(conn, status_code: str) -> pd.DataFrame:
    """Read the hull reconciliation rows for one status code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag "
        "FROM qnm.hull_reconciliation WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_hull_reconciliation_period: %d rows', len(frame))
    return frame


