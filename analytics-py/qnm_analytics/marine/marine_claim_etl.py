"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_claim_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine claim reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_claim_open(conn, claim_no: str) -> pd.DataFrame:
    """Read the marine claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg "
        "FROM qnm.marine_claim WHERE claim_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_claim_open: %d rows', len(frame))
    return frame


def load_marine_claim_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the marine claim rows for one remarks and tidy the column types."""
    query = (
        "SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg "
        "FROM qnm.marine_claim WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_claim_delta: %d rows', len(frame))
    return frame


def load_marine_claim_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the marine claim rows for one approved flag and tidy the column types."""
    query = (
        "SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg "
        "FROM qnm.marine_claim WHERE approved_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_claim_period: %d rows', len(frame))
    return frame


def load_marine_claim_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine claim rows for one priority and tidy the column types."""
    query = (
        "SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg "
        "FROM qnm.marine_claim WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_marine_claim_open_2: %d rows', len(frame))
    return frame


def is_marine_claim_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine claim reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


