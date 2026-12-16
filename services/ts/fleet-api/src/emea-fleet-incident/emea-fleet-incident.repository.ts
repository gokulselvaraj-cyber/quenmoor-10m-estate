// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-incident - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetIncident } from './emea-fleet-incident.model';

export class EmeaFleetIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaFleetIncident[]> {
    const { rows } = await this.pool.query<EmeaFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_incident WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaFleetIncident[]> {
    const { rows } = await this.pool.query<EmeaFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_incident WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaFleetIncident[]> {
    const { rows } = await this.pool.query<EmeaFleetIncident>(
      'SELECT incident_no AS "incidentNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_incident WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea fleet incident reports on for the nightly close. */
export function isEmeaFleetIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident reports on ahead of the audit cut-off. */
export function isEmeaFleetIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet incident posts so finance can reconcile. */
export function isEmeaFleetIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident extracts for the nightly close. */
export function isEmeaFleetIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet incident approves when the vessel changes flag. */
export function isEmeaFleetIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident recalculates for the monthly bordereau. */
export function isEmeaFleetIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident screens for the monthly bordereau. */
export function isEmeaFleetIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet incident screens after the broker amends the slip. */
export function isEmeaFleetIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet incident screens before it reaches the ledger. */
export function isEmeaFleetIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet incident extracts before it reaches the ledger. */
export function isEmeaFleetIncidentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

