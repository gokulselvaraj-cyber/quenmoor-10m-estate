// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-incident - for the claims handler queue

import { Pool } from 'pg';
import { CargoIncident } from './cargo-incident.model';

export class CargoIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<CargoIncident[]> {
    const { rows } = await this.pool.query<CargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.cargo_incident WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<CargoIncident[]> {
    const { rows } = await this.pool.query<CargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.cargo_incident WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<CargoIncident[]> {
    const { rows } = await this.pool.query<CargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.cargo_incident WHERE incident_no = $1 ORDER BY cargo_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

}

/** Cargo incident reverses for the monthly bordereau. */
export function isCargoIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident reconciles ahead of the audit cut-off. */
export function isCargoIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident enriches ahead of the audit cut-off. */
export function isCargoIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident reports on for the nightly close. */
export function isCargoIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident posts for the monthly bordereau. */
export function isCargoIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

