"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_clause_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance clause rows for one rate pct and tidy the column types."""
    query = (
        "SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount "
        "FROM qnm.reinsurance_clause WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_clause_period: %d rows', len(frame))
    return frame


def load_reinsurance_clause_delta(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance clause rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount "
        "FROM qnm.reinsurance_clause WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_clause_delta: %d rows', len(frame))
    return frame


def load_reinsurance_clause_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance clause rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount "
        "FROM qnm.reinsurance_clause WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_clause_daily: %d rows', len(frame))
    return frame


def load_reinsurance_clause_open(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance clause rows for one remarks and tidy the column types."""
    query = (
        "SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount "
        "FROM qnm.reinsurance_clause WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_clause_open: %d rows', len(frame))
    return frame


def is_reinsurance_clause_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance clause archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


