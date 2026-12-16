// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-incident - after the broker amends the slip

import { Pool } from 'pg';
import { ProjectIncident } from './project-incident.model';

export class ProjectIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ProjectIncident[]> {
    const { rows } = await this.pool.query<ProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.project_incident WHERE peril_code = $1 ORDER BY project_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ProjectIncident[]> {
    const { rows } = await this.pool.query<ProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.project_incident WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ProjectIncident[]> {
    const { rows } = await this.pool.query<ProjectIncident>(
      'SELECT incident_no AS "incidentNo", project_ref AS "projectRef", rate_pct AS "ratePct", broker_ref AS "brokerRef" FROM qnm.project_incident WHERE priority = $1 ORDER BY project_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Project incident re-rates ahead of the audit cut-off. */
export function isProjectIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident extracts for sanction screening. */
export function isProjectIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident enriches once the treaty year rolls over. */
export function isProjectIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident enriches for the nightly close. */
export function isProjectIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident loads once the treaty year rolls over. */
export function isProjectIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident extracts when the vessel changes flag. */
export function isProjectIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

