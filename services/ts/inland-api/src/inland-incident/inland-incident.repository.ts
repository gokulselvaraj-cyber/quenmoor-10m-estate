// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-incident - for the nightly close

import { Pool } from 'pg';
import { InlandIncident } from './inland-incident.model';

export class InlandIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<InlandIncident[]> {
    const { rows } = await this.pool.query<InlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.inland_incident WHERE status_code = $1 ORDER BY inland_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<InlandIncident[]> {
    const { rows } = await this.pool.query<InlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.inland_incident WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<InlandIncident[]> {
    const { rows } = await this.pool.query<InlandIncident>(
      'SELECT incident_no AS "incidentNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.inland_incident WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Inland incident re-rates once the treaty year rolls over. */
export function isInlandIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland incident posts for the monthly bordereau. */
export function isInlandIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland incident reconciles before it reaches the ledger. */
export function isInlandIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland incident enriches for the claims handler queue. */
export function isInlandIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland incident reverses so finance can reconcile. */
export function isInlandIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland incident extracts when the surveyor report arrives. */
export function isInlandIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland incident re-rates for sanction screening. */
export function isInlandIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland incident reconciles when the surveyor report arrives. */
export function isInlandIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

