"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_carrier_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project carrier rows for one lien flag and tidy the column types."""
    query = (
        "SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code "
        "FROM qnm.project_carrier WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_carrier_delta: %d rows', len(frame))
    return frame


def load_project_carrier_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the project carrier rows for one currency code and tidy the column types."""
    query = (
        "SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code "
        "FROM qnm.project_carrier WHERE currency_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_carrier_open: %d rows', len(frame))
    return frame


def is_project_carrier_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project carrier recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_carrier_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project carrier validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_carrier_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the project carrier rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code "
        "FROM qnm.project_carrier WHERE reserve_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_carrier_open_2: %d rows', len(frame))
    return frame


