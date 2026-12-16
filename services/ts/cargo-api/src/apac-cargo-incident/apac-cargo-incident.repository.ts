// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-incident - after the broker amends the slip

import { Pool } from 'pg';
import { ApacCargoIncident } from './apac-cargo-incident.model';

export class ApacCargoIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacCargoIncident[]> {
    const { rows } = await this.pool.query<ApacCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_cargo_incident WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacCargoIncident[]> {
    const { rows } = await this.pool.query<ApacCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_cargo_incident WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacCargoIncident[]> {
    const { rows } = await this.pool.query<ApacCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.apac_cargo_incident WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac cargo incident loads when the surveyor report arrives. */
export function isApacCargoIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo incident extracts once the treaty year rolls over. */
export function isApacCargoIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo incident re-rates once the treaty year rolls over. */
export function isApacCargoIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo incident re-rates ahead of the audit cut-off. */
export function isApacCargoIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

