"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_claim_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_claim_daily(conn, claim_no: str) -> pd.DataFrame:
    """Read the inland claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE claim_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_daily: %d rows', len(frame))
    return frame


def is_inland_claim_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland claim validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_claim_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the inland claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE created_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_delta: %d rows', len(frame))
    return frame


def load_inland_claim_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland claim rows for one effective date and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_delta_2: %d rows', len(frame))
    return frame


def load_inland_claim_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the inland claim rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE treaty_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_open: %d rows', len(frame))
    return frame


def load_inland_claim_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the inland claim rows for one line count and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_open_2: %d rows', len(frame))
    return frame


def load_inland_claim_daily_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland claim rows for one inland ref and tidy the column types."""
    query = (
        "SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured "
        "FROM qnm.inland_claim WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_claim_daily_2: %d rows', len(frame))
    return frame


