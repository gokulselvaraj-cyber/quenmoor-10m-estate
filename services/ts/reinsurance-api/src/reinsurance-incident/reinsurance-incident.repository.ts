// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-incident - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsuranceIncident } from './reinsurance-incident.model';

export class ReinsuranceIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", lien_flag AS "lienFlag" FROM qnm.reinsurance_incident WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", lien_flag AS "lienFlag" FROM qnm.reinsurance_incident WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<ReinsuranceIncident[]> {
    const { rows } = await this.pool.query<ReinsuranceIncident>(
      'SELECT incident_no AS "incidentNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", lien_flag AS "lienFlag" FROM qnm.reinsurance_incident WHERE incident_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [incidentNo],
    );
    return rows;
  }

}

/** Reinsurance incident archives so finance can reconcile. */
export function isReinsuranceIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident enriches when the surveyor report arrives. */
export function isReinsuranceIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident enriches for the monthly bordereau. */
export function isReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance incident loads before it reaches the ledger. */
export function isReinsuranceIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance incident validates once the treaty year rolls over. */
export function isReinsuranceIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident allocates for sanction screening. */
export function isReinsuranceIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance incident reports on after the broker amends the slip. */
export function isReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance incident recalculates for the quarter-end accrual. */
export function isReinsuranceIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident screens for the claims handler queue. */
export function isReinsuranceIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

