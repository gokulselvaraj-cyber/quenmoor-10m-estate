"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_endorsement_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability endorsement rows for one effective date and tidy the column types."""
    query = (
        "SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount "
        "FROM qnm.liability_endorsement WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_endorsement_delta: %d rows', len(frame))
    return frame


def load_liability_endorsement_period(conn, country_code: str) -> pd.DataFrame:
    """Read the liability endorsement rows for one country code and tidy the column types."""
    query = (
        "SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount "
        "FROM qnm.liability_endorsement WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_endorsement_period: %d rows', len(frame))
    return frame


def is_liability_endorsement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability endorsement flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_endorsement_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability endorsement extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_endorsement_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability endorsement enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_endorsement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability endorsement reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_endorsement_delta_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the liability endorsement rows for one net amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount "
        "FROM qnm.liability_endorsement WHERE net_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_endorsement_delta_2: %d rows', len(frame))
    return frame


def is_liability_endorsement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability endorsement re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_endorsement_open(conn, created_by: str) -> pd.DataFrame:
    """Read the liability endorsement rows for one created by and tidy the column types."""
    query = (
        "SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount "
        "FROM qnm.liability_endorsement WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_endorsement_open: %d rows', len(frame))
    return frame


def is_liability_endorsement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability endorsement extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_endorsement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability endorsement posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_endorsement_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability endorsement rows for one created by and tidy the column types."""
    query = (
        "SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount "
        "FROM qnm.liability_endorsement WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_endorsement_period_2: %d rows', len(frame))
    return frame


