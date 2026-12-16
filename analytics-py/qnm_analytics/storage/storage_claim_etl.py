"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_claim_daily(conn, claim_no: str) -> pd.DataFrame:
    """Read the storage claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE claim_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_daily: %d rows', len(frame))
    return frame


def is_storage_claim_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage claim enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_claim_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage claim recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_claim_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage claim rows for one insured name and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_delta: %d rows', len(frame))
    return frame


def is_storage_claim_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage claim reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_claim_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage claim rows for one storage ref and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_period: %d rows', len(frame))
    return frame


def load_storage_claim_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the storage claim rows for one net amount and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE net_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_daily_2: %d rows', len(frame))
    return frame


def is_storage_claim_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage claim approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_claim_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage claim rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_delta_2: %d rows', len(frame))
    return frame


def is_storage_claim_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage claim extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_claim_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage claim rows for one effective date and tidy the column types."""
    query = (
        "SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref "
        "FROM qnm.storage_claim WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_claim_open: %d rows', len(frame))
    return frame


def is_storage_claim_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage claim loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


