"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_policy_delta(conn, policy_no: str) -> pd.DataFrame:
    """Read the reinsurance policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref "
        "FROM qnm.reinsurance_policy WHERE policy_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_policy_delta: %d rows', len(frame))
    return frame


def load_reinsurance_policy_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the reinsurance policy rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref "
        "FROM qnm.reinsurance_policy WHERE surveyor_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_policy_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_policy_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance policy posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_policy_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance policy rows for one lien flag and tidy the column types."""
    query = (
        "SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref "
        "FROM qnm.reinsurance_policy WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_policy_period: %d rows', len(frame))
    return frame


def load_reinsurance_policy_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance policy rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref "
        "FROM qnm.reinsurance_policy WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_policy_daily: %d rows', len(frame))
    return frame


