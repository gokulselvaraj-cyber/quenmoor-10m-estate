"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_claim_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit claim rows for one net amount and tidy the column types."""
    query = (
        "SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount "
        "FROM qnm.transit_claim WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_claim_open: %d rows', len(frame))
    return frame


def load_transit_claim_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit claim rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount "
        "FROM qnm.transit_claim WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_claim_open_2: %d rows', len(frame))
    return frame


def load_transit_claim_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit claim rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount "
        "FROM qnm.transit_claim WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_claim_period: %d rows', len(frame))
    return frame


def is_transit_claim_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit claim extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_claim_period_2(conn, claim_no: str) -> pd.DataFrame:
    """Read the transit claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount "
        "FROM qnm.transit_claim WHERE claim_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_claim_period_2: %d rows', len(frame))
    return frame


def load_transit_claim_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit claim rows for one sum insured and tidy the column types."""
    query = (
        "SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount "
        "FROM qnm.transit_claim WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_claim_delta: %d rows', len(frame))
    return frame


def is_transit_claim_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit claim approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


