"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_vessel_open(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_open: %d rows', len(frame))
    return frame


def load_fleet_vessel_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet vessel rows for one approved flag and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_delta: %d rows', len(frame))
    return frame


def is_fleet_vessel_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet vessel reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_vessel_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the fleet vessel rows for one approved flag and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE approved_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_open_2: %d rows', len(frame))
    return frame


def load_fleet_vessel_open_3(conn, vessel_no: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE vessel_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_open_3: %d rows', len(frame))
    return frame


def load_fleet_vessel_delta_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_delta_2: %d rows', len(frame))
    return frame


def load_fleet_vessel_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE port_of_discharge = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_period: %d rows', len(frame))
    return frame


def load_fleet_vessel_delta_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_delta_3: %d rows', len(frame))
    return frame


def is_fleet_vessel_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet vessel screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_vessel_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet vessel rows for one sum insured and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_daily: %d rows', len(frame))
    return frame


def load_fleet_vessel_open_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet vessel rows for one contact email and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_open_4: %d rows', len(frame))
    return frame


def load_fleet_vessel_delta_4(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet vessel rows for one sum insured and tidy the column types."""
    query = (
        "SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg "
        "FROM qnm.fleet_vessel WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_fleet_vessel_delta_4: %d rows', len(frame))
    return frame


