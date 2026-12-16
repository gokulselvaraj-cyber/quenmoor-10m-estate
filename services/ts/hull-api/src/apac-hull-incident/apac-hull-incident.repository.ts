// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-incident - after the broker amends the slip

import { Pool } from 'pg';
import { ApacHullIncident } from './apac-hull-incident.model';

export class ApacHullIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacHullIncident[]> {
    const { rows } = await this.pool.query<ApacHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_hull_incident WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacHullIncident[]> {
    const { rows } = await this.pool.query<ApacHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_hull_incident WHERE priority = $1 ORDER BY hull_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<ApacHullIncident[]> {
    const { rows } = await this.pool.query<ApacHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_hull_incident WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac hull incident reports on so finance can reconcile. */
export function isApacHullIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident reconciles for the nightly close. */
export function isApacHullIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident posts for the claims handler queue. */
export function isApacHullIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

