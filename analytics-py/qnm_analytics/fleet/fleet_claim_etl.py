"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_claim_open(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet claim rows for one remarks and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_open: %d rows', len(frame))
    return frame


def is_fleet_claim_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet claim archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_claim_period(conn, claim_no: str) -> pd.DataFrame:
    """Read the fleet claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE claim_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_period: %d rows', len(frame))
    return frame


def load_fleet_claim_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the fleet claim rows for one container count and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE container_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_period_2: %d rows', len(frame))
    return frame


def load_fleet_claim_open_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet claim rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_open_2: %d rows', len(frame))
    return frame


def load_fleet_claim_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet claim rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_delta: %d rows', len(frame))
    return frame


def is_fleet_claim_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet claim reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_claim_period_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet claim rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_period_3: %d rows', len(frame))
    return frame


def is_fleet_claim_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet claim reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_claim_delta_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet claim rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_delta_2: %d rows', len(frame))
    return frame


def is_fleet_claim_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet claim enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_claim_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet claim rows for one remarks and tidy the column types."""
    query = (
        "SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount "
        "FROM qnm.fleet_claim WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_claim_daily: %d rows', len(frame))
    return frame


