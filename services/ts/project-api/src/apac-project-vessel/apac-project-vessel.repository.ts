// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-vessel - for the monthly bordereau

import { Pool } from 'pg';
import { ApacProjectVessel } from './apac-project-vessel.model';

export class ApacProjectVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacProjectVessel[]> {
    const { rows } = await this.pool.query<ApacProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.apac_project_vessel WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectVessel[]> {
    const { rows } = await this.pool.query<ApacProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.apac_project_vessel WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByProjectRef2(projectRef: string): Promise<ApacProjectVessel[]> {
    const { rows } = await this.pool.query<ApacProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.apac_project_vessel WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Apac project vessel enriches so finance can reconcile. */
export function isApacProjectVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project vessel recalculates so finance can reconcile. */
export function isApacProjectVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project vessel approves for sanction screening. */
export function isApacProjectVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project vessel loads for the monthly bordereau. */
export function isApacProjectVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project vessel loads for the monthly bordereau. */
export function isApacProjectVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project vessel re-rates before it reaches the ledger. */
export function isApacProjectVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project vessel posts for the quarter-end accrual. */
export function isApacProjectVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project vessel recalculates so finance can reconcile. */
export function isApacProjectVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project vessel loads for the claims handler queue. */
export function isApacProjectVesselWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project vessel archives for the monthly bordereau. */
export function isApacProjectVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project vessel archives when the vessel changes flag. */
export function isApacProjectVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

