// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-incident - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaReinsuranceIncident } from './emea-reinsurance-incident.model';

export class EmeaReinsuranceIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaReinsuranceIncident[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", status_code AS "statusCode" FROM qnm.emea_reinsurance_incident WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceIncident[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", status_code AS "statusCode" FROM qnm.emea_reinsurance_incident WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaReinsuranceIncident[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", status_code AS "statusCode" FROM qnm.emea_reinsurance_incident WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea reinsurance incident reconciles for the quarter-end accrual. */
export function isEmeaReinsuranceIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident recalculates after the broker amends the slip. */
export function isEmeaReinsuranceIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reverses so finance can reconcile. */
export function isEmeaReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reports on for the claims handler queue. */
export function isEmeaReinsuranceIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reports on for sanction screening. */
export function isEmeaReinsuranceIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident approves so finance can reconcile. */
export function isEmeaReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident screens when the surveyor report arrives. */
export function isEmeaReinsuranceIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident enriches so finance can reconcile. */
export function isEmeaReinsuranceIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident re-rates so finance can reconcile. */
export function isEmeaReinsuranceIncidentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident recalculates for the nightly close. */
export function isEmeaReinsuranceIncidentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

