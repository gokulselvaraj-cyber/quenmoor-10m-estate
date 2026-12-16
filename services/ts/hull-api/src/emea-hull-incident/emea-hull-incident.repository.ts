// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-incident - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaHullIncident } from './emea-hull-incident.model';

export class EmeaHullIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaHullIncident[]> {
    const { rows } = await this.pool.query<EmeaHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.emea_hull_incident WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaHullIncident[]> {
    const { rows } = await this.pool.query<EmeaHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.emea_hull_incident WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaHullIncident[]> {
    const { rows } = await this.pool.query<EmeaHullIncident>(
      'SELECT incident_no AS "incidentNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.emea_hull_incident WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea hull incident validates for sanction screening. */
export function isEmeaHullIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull incident extracts when the vessel changes flag. */
export function isEmeaHullIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

