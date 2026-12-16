// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-incident - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacProjectIncident } from './apac-project-incident.model';

export class ApacProjectIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacProjectIncident[]> {
    const { rows } = await this.pool.query<ApacProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.apac_project_incident WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacProjectIncident[]> {
    const { rows } = await this.pool.query<ApacProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.apac_project_incident WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacProjectIncident[]> {
    const { rows } = await this.pool.query<ApacProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", settlement_date AS "settlementDate", broker_ref AS "brokerRef" FROM qnm.apac_project_incident WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac project incident screens when the vessel changes flag. */
export function isApacProjectIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident screens when the vessel changes flag. */
export function isApacProjectIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident flags ahead of the audit cut-off. */
export function isApacProjectIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident allocates for the quarter-end accrual. */
export function isApacProjectIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident reconciles for the quarter-end accrual. */
export function isApacProjectIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident enriches for the claims handler queue. */
export function isApacProjectIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident approves for the claims handler queue. */
export function isApacProjectIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident posts so finance can reconcile. */
export function isApacProjectIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident re-rates for the claims handler queue. */
export function isApacProjectIncidentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

