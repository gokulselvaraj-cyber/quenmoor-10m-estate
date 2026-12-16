// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-incident - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineIncident } from './marine-incident.model';

export class MarineIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<MarineIncident[]> {
    const { rows } = await this.pool.query<MarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.marine_incident WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByIncidentNo(incidentNo: string): Promise<MarineIncident[]> {
    const { rows } = await this.pool.query<MarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.marine_incident WHERE incident_no = $1 ORDER BY marine_ref LIMIT 500',
      [incidentNo],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<MarineIncident[]> {
    const { rows } = await this.pool.query<MarineIncident>(
      'SELECT incident_no AS "incidentNo", marine_ref AS "marineRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.marine_incident WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Marine incident extracts when the surveyor report arrives. */
export function isMarineIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident re-rates for sanction screening. */
export function isMarineIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident re-rates once the treaty year rolls over. */
export function isMarineIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident reports on before it reaches the ledger. */
export function isMarineIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine incident posts after the broker amends the slip. */
export function isMarineIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident screens when the vessel changes flag. */
export function isMarineIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine incident approves once the treaty year rolls over. */
export function isMarineIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident approves so finance can reconcile. */
export function isMarineIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident extracts so finance can reconcile. */
export function isMarineIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

