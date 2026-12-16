"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_premium_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance premium rows for one contact email and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_daily: %d rows', len(frame))
    return frame


def is_reinsurance_premium_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance premium reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_premium_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance premium reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_premium_daily_2(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance premium rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_premium_daily_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance premium rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_daily_3: %d rows', len(frame))
    return frame


def is_reinsurance_premium_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance premium reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_premium_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance premium rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_open: %d rows', len(frame))
    return frame


def load_reinsurance_premium_daily_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance premium rows for one contact email and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_daily_4: %d rows', len(frame))
    return frame


def is_reinsurance_premium_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance premium extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_premium_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance premium screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_premium_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance premium screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_premium_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance premium flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_premium_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance premium approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_premium_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance premium rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_premium_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance premium rows for one insured name and tidy the column types."""
    query = (
        "SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref "
        "FROM qnm.reinsurance_premium WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_reinsurance_premium_delta: %d rows', len(frame))
    return frame


def is_reinsurance_premium_within_limit_14(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance premium screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


