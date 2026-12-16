"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_insured_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the liability insured rows for one created by and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_liability_insured_daily: %d rows', len(frame))
    return frame


def load_liability_insured_open(conn, insured_no: str) -> pd.DataFrame:
    """Read the liability insured rows for one insured no and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE insured_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_no,))
    log.info('load_liability_insured_open: %d rows', len(frame))
    return frame


def load_liability_insured_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the liability insured rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE gross_weight_kg = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    log.info('load_liability_insured_open_2: %d rows', len(frame))
    return frame


def load_liability_insured_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability insured rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    log.info('load_liability_insured_delta: %d rows', len(frame))
    return frame


def is_liability_insured_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability insured screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_insured_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability insured rows for one rate pct and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_liability_insured_delta_2: %d rows', len(frame))
    return frame


def is_liability_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability insured archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_insured_delta_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability insured rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    log.info('load_liability_insured_delta_3: %d rows', len(frame))
    return frame


def load_liability_insured_period(conn, line_count: int) -> pd.DataFrame:
    """Read the liability insured rows for one line count and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_liability_insured_period: %d rows', len(frame))
    return frame


def is_liability_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability insured recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_insured_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability insured rows for one lien flag and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_liability_insured_daily_2: %d rows', len(frame))
    return frame


def load_liability_insured_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability insured rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    log.info('load_liability_insured_period_2: %d rows', len(frame))
    return frame


def is_liability_insured_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability insured reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_insured_daily_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability insured rows for one liability ref and tidy the column types."""
    query = (
        "SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag "
        "FROM qnm.liability_insured WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    log.info('load_liability_insured_daily_3: %d rows', len(frame))
    return frame


