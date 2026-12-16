"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_adjuster_daily(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo adjuster rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag "
        "FROM qnm.cargo_adjuster WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_adjuster_daily: %d rows', len(frame))
    return frame


def is_cargo_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo adjuster extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_adjuster_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo adjuster rows for one contact email and tidy the column types."""
    query = (
        "SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag "
        "FROM qnm.cargo_adjuster WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_adjuster_open: %d rows', len(frame))
    return frame


def is_cargo_adjuster_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo adjuster validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_adjuster_delta(conn, adjuster_no: str) -> pd.DataFrame:
    """Read the cargo adjuster rows for one adjuster no and tidy the column types."""
    query = (
        "SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag "
        "FROM qnm.cargo_adjuster WHERE adjuster_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(adjuster_no,))
    log.info('load_cargo_adjuster_delta: %d rows', len(frame))
    return frame


