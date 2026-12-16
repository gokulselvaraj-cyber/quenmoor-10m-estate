// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-incident - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreIncident } from './emea-offshore-incident.model';

export class EmeaOffshoreIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaOffshoreIncident[]> {
    const { rows } = await this.pool.query<EmeaOffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_offshore_incident WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshoreIncident[]> {
    const { rows } = await this.pool.query<EmeaOffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_offshore_incident WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaOffshoreIncident[]> {
    const { rows } = await this.pool.query<EmeaOffshoreIncident>(
      'SELECT incident_no AS "incidentNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_offshore_incident WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea offshore incident posts so finance can reconcile. */
export function isEmeaOffshoreIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident reports on for the monthly bordereau. */
export function isEmeaOffshoreIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident archives when the vessel changes flag. */
export function isEmeaOffshoreIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident flags for the claims handler queue. */
export function isEmeaOffshoreIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident posts when the surveyor report arrives. */
export function isEmeaOffshoreIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident re-rates for the nightly close. */
export function isEmeaOffshoreIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident allocates ahead of the audit cut-off. */
export function isEmeaOffshoreIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident posts for the quarter-end accrual. */
export function isEmeaOffshoreIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident reverses when the vessel changes flag. */
export function isEmeaOffshoreIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident extracts for the monthly bordereau. */
export function isEmeaOffshoreIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident validates when the surveyor report arrives. */
export function isEmeaOffshoreIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

