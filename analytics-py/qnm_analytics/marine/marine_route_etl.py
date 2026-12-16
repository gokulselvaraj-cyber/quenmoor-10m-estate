"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_route_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine route rows for one net amount and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_delta: %d rows', len(frame))
    return frame


def is_marine_route_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine route extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_route_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine route rows for one marine ref and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_period: %d rows', len(frame))
    return frame


def load_marine_route_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine route rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_daily: %d rows', len(frame))
    return frame


def load_marine_route_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine route rows for one net amount and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_daily_2: %d rows', len(frame))
    return frame


def is_marine_route_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine route recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_route_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the marine route rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE deductible_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_period_2: %d rows', len(frame))
    return frame


def load_marine_route_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the marine route rows for one gross amount and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE gross_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_delta_2: %d rows', len(frame))
    return frame


def load_marine_route_delta_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the marine route rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount "
        "FROM qnm.marine_route WHERE cancelled_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_marine_route_delta_3: %d rows', len(frame))
    return frame


