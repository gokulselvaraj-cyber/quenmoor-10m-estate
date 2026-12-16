"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reconciliation reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_reconciliation_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit reconciliation rows for one effective date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_transit_reconciliation_delta: %d rows', len(frame))
    return frame


def is_transit_reconciliation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reconciliation allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_reconciliation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reconciliation reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_reconciliation_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the transit reconciliation rows for one quantity and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_transit_reconciliation_daily: %d rows', len(frame))
    return frame


def load_transit_reconciliation_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit reconciliation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_transit_reconciliation_period: %d rows', len(frame))
    return frame


def load_transit_reconciliation_open(conn, remarks: str) -> pd.DataFrame:
    """Read the transit reconciliation rows for one remarks and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE remarks = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_transit_reconciliation_open: %d rows', len(frame))
    return frame


def load_transit_reconciliation_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit reconciliation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_transit_reconciliation_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit reconciliation rows for one port of loading and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_reconciliation_open_2: %d rows', len(frame))
    return frame


def is_transit_reconciliation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit reconciliation reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_reconciliation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit reconciliation archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_reconciliation_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit reconciliation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_transit_reconciliation_open_3: %d rows', len(frame))
    return frame


def load_transit_reconciliation_open_4(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit reconciliation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    log.info('load_transit_reconciliation_open_4: %d rows', len(frame))
    return frame


def is_transit_reconciliation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit reconciliation allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_reconciliation_delta_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit reconciliation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT reconciliation_no, transit_ref, contact_email, voyage_ref, quantity, cargo_class "
        "FROM qnm.transit_reconciliation WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_transit_reconciliation_delta_2: %d rows', len(frame))
    return frame


