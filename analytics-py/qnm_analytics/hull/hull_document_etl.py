"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_document_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull document rows for one rate pct and tidy the column types."""
    query = (
        "SELECT document_no, hull_ref, rate_pct, sum_insured, priority, settlement_date "
        "FROM qnm.hull_document WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_document_daily: %d rows', len(frame))
    return frame


def load_hull_document_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull document rows for one expiry date and tidy the column types."""
    query = (
        "SELECT document_no, hull_ref, rate_pct, sum_insured, priority, settlement_date "
        "FROM qnm.hull_document WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_document_daily_2: %d rows', len(frame))
    return frame


def load_hull_document_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull document rows for one gross amount and tidy the column types."""
    query = (
        "SELECT document_no, hull_ref, rate_pct, sum_insured, priority, settlement_date "
        "FROM qnm.hull_document WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_document_delta: %d rows', len(frame))
    return frame


