"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_claim_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore claim flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_claim_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore claim rows for one rate pct and tidy the column types."""
    query = (
        "SELECT claim_no, offshore_ref, vessel_name, status_code, surveyor_ref, priority "
        "FROM qnm.offshore_claim WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_offshore_claim_period: %d rows', len(frame))
    return frame


def load_offshore_claim_period_2(conn, claim_no: str) -> pd.DataFrame:
    """Read the offshore claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, offshore_ref, vessel_name, status_code, surveyor_ref, priority "
        "FROM qnm.offshore_claim WHERE claim_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    log.info('load_offshore_claim_period_2: %d rows', len(frame))
    return frame


def is_offshore_claim_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore claim reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_claim_open(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore claim rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT claim_no, offshore_ref, vessel_name, status_code, surveyor_ref, priority "
        "FROM qnm.offshore_claim WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    log.info('load_offshore_claim_open: %d rows', len(frame))
    return frame


def is_offshore_claim_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore claim validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


