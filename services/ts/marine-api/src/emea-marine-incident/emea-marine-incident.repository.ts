// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-incident - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineIncident } from './emea-marine-incident.model';

export class EmeaMarineIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaMarineIncident[]> {
    const { rows } = await this.pool.query<EmeaMarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", cancelled_flag AS "cancelledFlag" FROM qnm.emea_marine_incident WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaMarineIncident[]> {
    const { rows } = await this.pool.query<EmeaMarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", cancelled_flag AS "cancelledFlag" FROM qnm.emea_marine_incident WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaMarineIncident[]> {
    const { rows } = await this.pool.query<EmeaMarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", cancelled_flag AS "cancelledFlag" FROM qnm.emea_marine_incident WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea marine incident flags after the broker amends the slip. */
export function isEmeaMarineIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident reports on ahead of the audit cut-off. */
export function isEmeaMarineIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine incident enriches ahead of the audit cut-off. */
export function isEmeaMarineIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident reconciles once the treaty year rolls over. */
export function isEmeaMarineIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident extracts for the claims handler queue. */
export function isEmeaMarineIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine incident re-rates when the surveyor report arrives. */
export function isEmeaMarineIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine incident re-rates after the broker amends the slip. */
export function isEmeaMarineIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident reports on when the surveyor report arrives. */
export function isEmeaMarineIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident flags before it reaches the ledger. */
export function isEmeaMarineIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

