// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-incident - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetIncident } from './fleet-incident.model';

export class FleetIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<FleetIncident[]> {
    const { rows } = await this.pool.query<FleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.fleet_incident WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<FleetIncident[]> {
    const { rows } = await this.pool.query<FleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.fleet_incident WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<FleetIncident[]> {
    const { rows } = await this.pool.query<FleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.fleet_incident WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Fleet incident re-rates for the claims handler queue. */
export function isFleetIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident posts before it reaches the ledger. */
export function isFleetIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet incident loads after the broker amends the slip. */
export function isFleetIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident enriches for the monthly bordereau. */
export function isFleetIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet incident reports on for the nightly close. */
export function isFleetIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet incident reports on after the broker amends the slip. */
export function isFleetIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident posts when the surveyor report arrives. */
export function isFleetIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident screens when the surveyor report arrives. */
export function isFleetIncidentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet incident reverses for sanction screening. */
export function isFleetIncidentWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet incident reconciles when the surveyor report arrives. */
export function isFleetIncidentWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

