// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-incident - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaProjectIncident } from './emea-project-incident.model';

export class EmeaProjectIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaProjectIncident[]> {
    const { rows } = await this.pool.query<EmeaProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", sum_insured AS "sumInsured", status_code AS "statusCode" FROM qnm.emea_project_incident WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<EmeaProjectIncident[]> {
    const { rows } = await this.pool.query<EmeaProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", sum_insured AS "sumInsured", status_code AS "statusCode" FROM qnm.emea_project_incident WHERE incident_no = $1 ORDER BY project_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectIncident[]> {
    const { rows } = await this.pool.query<EmeaProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", sum_insured AS "sumInsured", status_code AS "statusCode" FROM qnm.emea_project_incident WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project incident reconciles for the quarter-end accrual. */
export function isEmeaProjectIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project incident posts for the nightly close. */
export function isEmeaProjectIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident reports on after the broker amends the slip. */
export function isEmeaProjectIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident reverses before it reaches the ledger. */
export function isEmeaProjectIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project incident flags for the claims handler queue. */
export function isEmeaProjectIncidentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

