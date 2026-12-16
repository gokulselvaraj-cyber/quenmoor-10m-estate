// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-hold - for the monthly bordereau

import { Pool } from 'pg';
import { ApacProjectHold } from './apac-project-hold.model';

export class ApacProjectHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacProjectHold[]> {
    const { rows } = await this.pool.query<ApacProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_project_hold WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacProjectHold[]> {
    const { rows } = await this.pool.query<ApacProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_project_hold WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectHold[]> {
    const { rows } = await this.pool.query<ApacProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_project_hold WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Apac project hold reports on for the monthly bordereau. */
export function isApacProjectHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold re-rates for the nightly close. */
export function isApacProjectHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold archives when the vessel changes flag. */
export function isApacProjectHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold re-rates for the claims handler queue. */
export function isApacProjectHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold extracts ahead of the audit cut-off. */
export function isApacProjectHoldWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold archives for the monthly bordereau. */
export function isApacProjectHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold allocates for the nightly close. */
export function isApacProjectHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold screens for the monthly bordereau. */
export function isApacProjectHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold reconciles when the surveyor report arrives. */
export function isApacProjectHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold posts ahead of the audit cut-off. */
export function isApacProjectHoldWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold re-rates once the treaty year rolls over. */
export function isApacProjectHoldWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

