"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_statement_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance statement rows for one insured name and tidy the column types."""
    query = (
        "SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code "
        "FROM qnm.reinsurance_statement WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_statement_open: %d rows', len(frame))
    return frame


def load_reinsurance_statement_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance statement rows for one status code and tidy the column types."""
    query = (
        "SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code "
        "FROM qnm.reinsurance_statement WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_reinsurance_statement_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_statement_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the reinsurance statement rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code "
        "FROM qnm.reinsurance_statement WHERE port_of_discharge = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_reinsurance_statement_delta: %d rows', len(frame))
    return frame


def load_reinsurance_statement_period(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance statement rows for one status code and tidy the column types."""
    query = (
        "SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code "
        "FROM qnm.reinsurance_statement WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_reinsurance_statement_period: %d rows', len(frame))
    return frame


def load_reinsurance_statement_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the reinsurance statement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code "
        "FROM qnm.reinsurance_statement WHERE vessel_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_reinsurance_statement_delta_2: %d rows', len(frame))
    return frame


