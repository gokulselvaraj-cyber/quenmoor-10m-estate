"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_limit_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the reinsurance limit rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE voyage_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_daily: %d rows', len(frame))
    return frame


def load_reinsurance_limit_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance limit rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_open: %d rows', len(frame))
    return frame


def is_reinsurance_limit_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance limit posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_limit_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance limit rows for one peril code and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_limit_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance limit rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_delta: %d rows', len(frame))
    return frame


def load_reinsurance_limit_period(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance limit rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_period: %d rows', len(frame))
    return frame


def load_reinsurance_limit_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance limit rows for one insured name and tidy the column types."""
    query = (
        "SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount "
        "FROM qnm.reinsurance_limit WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_limit_delta_2: %d rows', len(frame))
    return frame


