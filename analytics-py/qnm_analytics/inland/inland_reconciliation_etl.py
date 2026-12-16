"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_reconciliation_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland reconciliation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount "
        "FROM qnm.inland_reconciliation WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_reconciliation_period: %d rows', len(frame))
    return frame


def load_inland_reconciliation_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland reconciliation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount "
        "FROM qnm.inland_reconciliation WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_reconciliation_delta: %d rows', len(frame))
    return frame


def load_inland_reconciliation_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland reconciliation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount "
        "FROM qnm.inland_reconciliation WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_reconciliation_daily: %d rows', len(frame))
    return frame


def load_inland_reconciliation_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland reconciliation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount "
        "FROM qnm.inland_reconciliation WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_reconciliation_daily_2: %d rows', len(frame))
    return frame


