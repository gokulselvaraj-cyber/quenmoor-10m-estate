"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_tariff_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance tariff archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_tariff_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the reinsurance tariff rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct "
        "FROM qnm.reinsurance_tariff WHERE surveyor_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_tariff_period: %d rows', len(frame))
    return frame


def is_reinsurance_tariff_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance tariff posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_tariff_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance tariff rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct "
        "FROM qnm.reinsurance_tariff WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_tariff_open: %d rows', len(frame))
    return frame


def load_reinsurance_tariff_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the reinsurance tariff rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT tariff_no, reinsurance_ref, container_count, deductible_amount, contact_email, rate_pct "
        "FROM qnm.reinsurance_tariff WHERE surveyor_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_tariff_open_2: %d rows', len(frame))
    return frame


