// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-incident - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaTransitIncident } from './emea-transit-incident.model';

export class EmeaTransitIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitIncident[]> {
    const { rows } = await this.pool.query<EmeaTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_transit_incident WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaTransitIncident[]> {
    const { rows } = await this.pool.query<EmeaTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_transit_incident WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaTransitIncident[]> {
    const { rows } = await this.pool.query<EmeaTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", net_amount AS "netAmount" FROM qnm.emea_transit_incident WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea transit incident validates for sanction screening. */
export function isEmeaTransitIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident approves when the surveyor report arrives. */
export function isEmeaTransitIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

