"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_cancellation_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_open: %d rows', len(frame))
    return frame


def load_hull_cancellation_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the hull cancellation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE gross_weight_kg = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_daily: %d rows', len(frame))
    return frame


def load_hull_cancellation_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the hull cancellation rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE treaty_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_period: %d rows', len(frame))
    return frame


def load_hull_cancellation_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_daily_2: %d rows', len(frame))
    return frame


def is_hull_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull cancellation reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_cancellation_delta(conn, priority: int) -> pd.DataFrame:
    """Read the hull cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_delta: %d rows', len(frame))
    return frame


def is_hull_cancellation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull cancellation allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_cancellation_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the hull cancellation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE settlement_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_delta_2: %d rows', len(frame))
    return frame


def load_hull_cancellation_delta_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull cancellation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_delta_3: %d rows', len(frame))
    return frame


def is_hull_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_cancellation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_cancellation_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull cancellation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_period_2: %d rows', len(frame))
    return frame


def load_hull_cancellation_period_3(conn, priority: int) -> pd.DataFrame:
    """Read the hull cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag "
        "FROM qnm.hull_cancellation WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_cancellation_period_3: %d rows', len(frame))
    return frame


