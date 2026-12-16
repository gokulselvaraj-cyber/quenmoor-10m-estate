"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_endorsement_open(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore endorsement rows for one container count and tidy the column types."""
    query = (
        "SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag "
        "FROM qnm.offshore_endorsement WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_offshore_endorsement_open: %d rows', len(frame))
    return frame


def load_offshore_endorsement_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore endorsement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag "
        "FROM qnm.offshore_endorsement WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_offshore_endorsement_delta: %d rows', len(frame))
    return frame


def load_offshore_endorsement_period(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore endorsement rows for one container count and tidy the column types."""
    query = (
        "SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag "
        "FROM qnm.offshore_endorsement WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_offshore_endorsement_period: %d rows', len(frame))
    return frame


def is_offshore_endorsement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore endorsement reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_endorsement_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore endorsement rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, offshore_ref, container_count, cargo_class, insured_name, cancelled_flag "
        "FROM qnm.offshore_endorsement WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    log.info('load_offshore_endorsement_period_2: %d rows', len(frame))
    return frame


