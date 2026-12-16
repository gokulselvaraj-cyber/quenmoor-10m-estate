// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - for the monthly bordereau

import { Pool } from 'pg';
import { ApacFleetIncident } from './apac-fleet-incident.model';

export class ApacFleetIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacFleetIncident[]> {
    const { rows } = await this.pool.query<ApacFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_incident WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacFleetIncident[]> {
    const { rows } = await this.pool.query<ApacFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_incident WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacFleetIncident[]> {
    const { rows } = await this.pool.query<ApacFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", sum_insured AS "sumInsured" FROM qnm.apac_fleet_incident WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac fleet incident enriches for the claims handler queue. */
export function isApacFleetIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates once the treaty year rolls over. */
export function isApacFleetIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident reports on so finance can reconcile. */
export function isApacFleetIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident allocates for the monthly bordereau. */
export function isApacFleetIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident recalculates for the monthly bordereau. */
export function isApacFleetIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates for sanction screening. */
export function isApacFleetIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

