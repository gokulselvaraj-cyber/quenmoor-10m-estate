"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_payment_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull payment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT payment_no, hull_ref, port_of_discharge, line_count, lien_flag, vessel_name "
        "FROM qnm.hull_payment WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_hull_payment_daily: %d rows', len(frame))
    return frame


def is_hull_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull payment enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_payment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull payment reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_payment_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull payment rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT payment_no, hull_ref, port_of_discharge, line_count, lien_flag, vessel_name "
        "FROM qnm.hull_payment WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_hull_payment_period: %d rows', len(frame))
    return frame


def is_hull_payment_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull payment screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


