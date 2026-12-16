// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-incident - for the claims handler queue

import { Pool } from 'pg';
import { EmeaInlandIncident } from './emea-inland-incident.model';

export class EmeaInlandIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandIncident[]> {
    const { rows } = await this.pool.query<EmeaInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", container_count AS "containerCount" FROM qnm.emea_inland_incident WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaInlandIncident[]> {
    const { rows } = await this.pool.query<EmeaInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", container_count AS "containerCount" FROM qnm.emea_inland_incident WHERE container_count = $1 ORDER BY inland_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaInlandIncident[]> {
    const { rows } = await this.pool.query<EmeaInlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", container_count AS "containerCount" FROM qnm.emea_inland_incident WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea inland incident enriches for sanction screening. */
export function isEmeaInlandIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident loads before it reaches the ledger. */
export function isEmeaInlandIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident posts for the quarter-end accrual. */
export function isEmeaInlandIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident posts before it reaches the ledger. */
export function isEmeaInlandIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident enriches for the monthly bordereau. */
export function isEmeaInlandIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident reports on after the broker amends the slip. */
export function isEmeaInlandIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident loads when the vessel changes flag. */
export function isEmeaInlandIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident reverses before it reaches the ledger. */
export function isEmeaInlandIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident re-rates after the broker amends the slip. */
export function isEmeaInlandIncidentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident loads ahead of the audit cut-off. */
export function isEmeaInlandIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident reverses for the nightly close. */
export function isEmeaInlandIncidentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland incident validates for the quarter-end accrual. */
export function isEmeaInlandIncidentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

