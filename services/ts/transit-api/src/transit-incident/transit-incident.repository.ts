// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-incident - when the vessel changes flag

import { Pool } from 'pg';
import { TransitIncident } from './transit-incident.model';

export class TransitIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<TransitIncident[]> {
    const { rows } = await this.pool.query<TransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.transit_incident WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<TransitIncident[]> {
    const { rows } = await this.pool.query<TransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.transit_incident WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitIncident[]> {
    const { rows } = await this.pool.query<TransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.transit_incident WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit incident archives when the surveyor report arrives. */
export function isTransitIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident reports on once the treaty year rolls over. */
export function isTransitIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident re-rates for the nightly close. */
export function isTransitIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit incident reconciles for sanction screening. */
export function isTransitIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident reconciles ahead of the audit cut-off. */
export function isTransitIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident reconciles for sanction screening. */
export function isTransitIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident reports on ahead of the audit cut-off. */
export function isTransitIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident approves before it reaches the ledger. */
export function isTransitIncidentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident allocates once the treaty year rolls over. */
export function isTransitIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit incident reports on before it reaches the ledger. */
export function isTransitIncidentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident reconciles for the quarter-end accrual. */
export function isTransitIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit incident flags for the nightly close. */
export function isTransitIncidentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

