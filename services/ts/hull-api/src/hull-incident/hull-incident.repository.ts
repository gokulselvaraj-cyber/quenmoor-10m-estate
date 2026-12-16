// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-incident - before it reaches the ledger

import { Pool } from 'pg';
import { HullIncident } from './hull-incident.model';

export class HullIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<HullIncident[]> {
    const { rows } = await this.pool.query<HullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_by AS "createdBy" FROM qnm.hull_incident WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullIncident[]> {
    const { rows } = await this.pool.query<HullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_by AS "createdBy" FROM qnm.hull_incident WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<HullIncident[]> {
    const { rows } = await this.pool.query<HullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_by AS "createdBy" FROM qnm.hull_incident WHERE remarks = $1 ORDER BY hull_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Hull incident screens for the quarter-end accrual. */
export function isHullIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull incident recalculates before it reaches the ledger. */
export function isHullIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull incident screens ahead of the audit cut-off. */
export function isHullIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull incident extracts for sanction screening. */
export function isHullIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull incident loads for the claims handler queue. */
export function isHullIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull incident reconciles when the surveyor report arrives. */
export function isHullIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull incident archives so finance can reconcile. */
export function isHullIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull incident re-rates when the vessel changes flag. */
export function isHullIncidentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull incident reverses for the monthly bordereau. */
export function isHullIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull incident validates before it reaches the ledger. */
export function isHullIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

