"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_referral_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance referral reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_referral_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance referral flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_referral_period(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance referral rows for one line count and tidy the column types."""
    query = (
        "SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag "
        "FROM qnm.reinsurance_referral WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_referral_period: %d rows', len(frame))
    return frame


def load_reinsurance_referral_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the reinsurance referral rows for one currency code and tidy the column types."""
    query = (
        "SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag "
        "FROM qnm.reinsurance_referral WHERE currency_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_referral_delta: %d rows', len(frame))
    return frame


def load_reinsurance_referral_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the reinsurance referral rows for one currency code and tidy the column types."""
    query = (
        "SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag "
        "FROM qnm.reinsurance_referral WHERE currency_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_reinsurance_referral_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_referral_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance referral archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_referral_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance referral screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


