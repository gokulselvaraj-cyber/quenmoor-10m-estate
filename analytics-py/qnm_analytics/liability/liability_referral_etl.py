"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_referral_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability referral rows for one port of loading and tidy the column types."""
    query = (
        "SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref "
        "FROM qnm.liability_referral WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_referral_delta: %d rows', len(frame))
    return frame


def is_liability_referral_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability referral recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_referral_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability referral reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_referral_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability referral rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref "
        "FROM qnm.liability_referral WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_liability_referral_daily: %d rows', len(frame))
    return frame


def load_liability_referral_open(conn, referral_no: str) -> pd.DataFrame:
    """Read the liability referral rows for one referral no and tidy the column types."""
    query = (
        "SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref "
        "FROM qnm.liability_referral WHERE referral_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(referral_no,))
    log.info('load_liability_referral_open: %d rows', len(frame))
    return frame


def is_liability_referral_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability referral validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


