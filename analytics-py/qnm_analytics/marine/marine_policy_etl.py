"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_policy_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine policy posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_policy_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine policy rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT policy_no, marine_ref, insured_name, vessel_name, port_of_loading, net_amount "
        "FROM qnm.marine_policy WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_policy_delta: %d rows', len(frame))
    return frame


def load_marine_policy_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine policy rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT policy_no, marine_ref, insured_name, vessel_name, port_of_loading, net_amount "
        "FROM qnm.marine_policy WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_policy_open: %d rows', len(frame))
    return frame


def load_marine_policy_daily(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine policy rows for one marine ref and tidy the column types."""
    query = (
        "SELECT policy_no, marine_ref, insured_name, vessel_name, port_of_loading, net_amount "
        "FROM qnm.marine_policy WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_policy_daily: %d rows', len(frame))
    return frame


