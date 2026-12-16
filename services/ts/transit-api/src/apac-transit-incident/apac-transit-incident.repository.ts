// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-incident - when the vessel changes flag

import { Pool } from 'pg';
import { ApacTransitIncident } from './apac-transit-incident.model';

export class ApacTransitIncidentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacTransitIncident[]> {
    const { rows } = await this.pool.query<ApacTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_incident WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacTransitIncident[]> {
    const { rows } = await this.pool.query<ApacTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_incident WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacTransitIncident[]> {
    const { rows } = await this.pool.query<ApacTransitIncident>(
      'SELECT incident_no AS "incidentNo", transit_ref AS "transitRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_incident WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac transit incident posts after the broker amends the slip. */
export function isApacTransitIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit incident allocates when the surveyor report arrives. */
export function isApacTransitIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident recalculates for the quarter-end accrual. */
export function isApacTransitIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit incident re-rates before it reaches the ledger. */
export function isApacTransitIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident reports on ahead of the audit cut-off. */
export function isApacTransitIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident extracts for the quarter-end accrual. */
export function isApacTransitIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit incident reconciles ahead of the audit cut-off. */
export function isApacTransitIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit incident re-rates after the broker amends the slip. */
export function isApacTransitIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident reverses ahead of the audit cut-off. */
export function isApacTransitIncidentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident flags when the surveyor report arrives. */
export function isApacTransitIncidentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit incident re-rates for sanction screening. */
export function isApacTransitIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident screens for the claims handler queue. */
export function isApacTransitIncidentWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

