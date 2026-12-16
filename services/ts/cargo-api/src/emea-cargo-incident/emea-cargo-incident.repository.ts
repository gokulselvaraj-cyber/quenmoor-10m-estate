// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-incident - so finance can reconcile

import { Pool } from 'pg';
import { EmeaCargoIncident } from './emea-cargo-incident.model';

export class EmeaCargoIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByIncidentNo(incidentNo: string): Promise<EmeaCargoIncident[]> {
    const { rows } = await this.pool.query<EmeaCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_cargo_incident WHERE incident_no = $1 ORDER BY cargo_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaCargoIncident[]> {
    const { rows } = await this.pool.query<EmeaCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_cargo_incident WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaCargoIncident[]> {
    const { rows } = await this.pool.query<EmeaCargoIncident>(
      'SELECT incident_no AS "incidentNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_cargo_incident WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea cargo incident enriches when the surveyor report arrives. */
export function isEmeaCargoIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident approves when the vessel changes flag. */
export function isEmeaCargoIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident validates when the surveyor report arrives. */
export function isEmeaCargoIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo incident loads before it reaches the ledger. */
export function isEmeaCargoIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident extracts for sanction screening. */
export function isEmeaCargoIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident reports on for the claims handler queue. */
export function isEmeaCargoIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo incident reports on for the quarter-end accrual. */
export function isEmeaCargoIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

