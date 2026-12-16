"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_route_period(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore route rows for one line count and tidy the column types."""
    query = (
        "SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg "
        "FROM qnm.offshore_route WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_route_period: %d rows', len(frame))
    return frame


def load_offshore_route_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore route rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg "
        "FROM qnm.offshore_route WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_offshore_route_delta: %d rows', len(frame))
    return frame


def is_offshore_route_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore route posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


