"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_treaty_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance treaty rows for one line count and tidy the column types."""
    query = (
        "SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count "
        "FROM qnm.reinsurance_treaty WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_reinsurance_treaty_delta: %d rows', len(frame))
    return frame


def is_reinsurance_treaty_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance treaty recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_treaty_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance treaty re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_treaty_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance treaty validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_treaty_period(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance treaty rows for one line count and tidy the column types."""
    query = (
        "SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count "
        "FROM qnm.reinsurance_treaty WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_reinsurance_treaty_period: %d rows', len(frame))
    return frame


def is_reinsurance_treaty_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance treaty extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_treaty_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance treaty rows for one cargo class and tidy the column types."""
    query = (
        "SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count "
        "FROM qnm.reinsurance_treaty WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_reinsurance_treaty_open: %d rows', len(frame))
    return frame


def load_reinsurance_treaty_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the reinsurance treaty rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT treaty_no, reinsurance_ref, cargo_class, peril_code, surveyor_ref, line_count "
        "FROM qnm.reinsurance_treaty WHERE surveyor_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_reinsurance_treaty_open_2: %d rows', len(frame))
    return frame


