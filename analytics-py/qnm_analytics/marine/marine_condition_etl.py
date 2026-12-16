"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_condition_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine condition posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_condition_delta(conn, condition_no: str) -> pd.DataFrame:
    """Read the marine condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount "
        "FROM qnm.marine_condition WHERE condition_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_condition_delta: %d rows', len(frame))
    return frame


def load_marine_condition_delta_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine condition rows for one marine ref and tidy the column types."""
    query = (
        "SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount "
        "FROM qnm.marine_condition WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_condition_delta_2: %d rows', len(frame))
    return frame


def load_marine_condition_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine condition rows for one net amount and tidy the column types."""
    query = (
        "SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount "
        "FROM qnm.marine_condition WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_condition_open: %d rows', len(frame))
    return frame


def load_marine_condition_delta_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine condition rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount "
        "FROM qnm.marine_condition WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_condition_delta_3: %d rows', len(frame))
    return frame


