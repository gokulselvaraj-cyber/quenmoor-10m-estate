// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-hold - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectHold } from './emea-project-hold.model';

export class EmeaProjectHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaProjectHold[]> {
    const { rows } = await this.pool.query<EmeaProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_project_hold WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaProjectHold[]> {
    const { rows } = await this.pool.query<EmeaProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_project_hold WHERE created_ts = $1 ORDER BY project_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectHold[]> {
    const { rows } = await this.pool.query<EmeaProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_project_hold WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea project hold screens after the broker amends the slip. */
export function isEmeaProjectHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold extracts for sanction screening. */
export function isEmeaProjectHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold screens ahead of the audit cut-off. */
export function isEmeaProjectHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold flags once the treaty year rolls over. */
export function isEmeaProjectHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold validates for the monthly bordereau. */
export function isEmeaProjectHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold re-rates after the broker amends the slip. */
export function isEmeaProjectHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold enriches for the quarter-end accrual. */
export function isEmeaProjectHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold screens ahead of the audit cut-off. */
export function isEmeaProjectHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold posts after the broker amends the slip. */
export function isEmeaProjectHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

