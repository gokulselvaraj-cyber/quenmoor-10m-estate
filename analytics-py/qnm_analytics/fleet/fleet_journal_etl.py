"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_journal_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the fleet journal rows for one vessel name and tidy the column types."""
    query = (
        "SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name "
        "FROM qnm.fleet_journal WHERE vessel_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_fleet_journal_delta: %d rows', len(frame))
    return frame


def is_fleet_journal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_journal_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet journal rows for one effective date and tidy the column types."""
    query = (
        "SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name "
        "FROM qnm.fleet_journal WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_fleet_journal_period: %d rows', len(frame))
    return frame


def is_fleet_journal_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_journal_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the fleet journal rows for one effective date and tidy the column types."""
    query = (
        "SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name "
        "FROM qnm.fleet_journal WHERE effective_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_fleet_journal_period_2: %d rows', len(frame))
    return frame


