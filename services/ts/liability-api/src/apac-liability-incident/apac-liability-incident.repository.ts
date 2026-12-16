// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-incident - for the claims handler queue

import { Pool } from 'pg';
import { ApacLiabilityIncident } from './apac-liability-incident.model';

export class ApacLiabilityIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacLiabilityIncident[]> {
    const { rows } = await this.pool.query<ApacLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.apac_liability_incident WHERE peril_code = $1 ORDER BY liability_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<ApacLiabilityIncident[]> {
    const { rows } = await this.pool.query<ApacLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.apac_liability_incident WHERE peril_code = $1 ORDER BY liability_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacLiabilityIncident[]> {
    const { rows } = await this.pool.query<ApacLiabilityIncident>(
      'SELECT incident_no AS "incidentNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.apac_liability_incident WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac liability incident reverses before it reaches the ledger. */
export function isApacLiabilityIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident recalculates when the vessel changes flag. */
export function isApacLiabilityIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident re-rates ahead of the audit cut-off. */
export function isApacLiabilityIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident allocates so finance can reconcile. */
export function isApacLiabilityIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident screens so finance can reconcile. */
export function isApacLiabilityIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident enriches for the nightly close. */
export function isApacLiabilityIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident screens so finance can reconcile. */
export function isApacLiabilityIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

