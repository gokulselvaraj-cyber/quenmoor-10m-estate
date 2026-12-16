"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_depot_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull depot approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_depot_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull depot rows for one sum insured and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_period: %d rows', len(frame))
    return frame


def load_hull_depot_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull depot rows for one lien flag and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_delta: %d rows', len(frame))
    return frame


def load_hull_depot_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the hull depot rows for one quantity and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_delta_2: %d rows', len(frame))
    return frame


def load_hull_depot_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull depot rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_period_2: %d rows', len(frame))
    return frame


def load_hull_depot_delta_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the hull depot rows for one approved flag and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE approved_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_delta_3: %d rows', len(frame))
    return frame


def load_hull_depot_open(conn, depot_no: str) -> pd.DataFrame:
    """Read the hull depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE depot_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_open: %d rows', len(frame))
    return frame


def load_hull_depot_open_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull depot rows for one hull ref and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_open_2: %d rows', len(frame))
    return frame


def load_hull_depot_delta_4(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull depot rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT depot_no, hull_ref, port_of_discharge, remarks, quantity, deductible_amount "
        "FROM qnm.hull_depot WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_depot_delta_4: %d rows', len(frame))
    return frame


