// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-depot - for the quarter-end accrual

import { Pool } from 'pg';
import { ProjectDepot } from './project-depot.model';

export class ProjectDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ProjectDepot[]> {
    const { rows } = await this.pool.query<ProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.project_depot WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ProjectDepot[]> {
    const { rows } = await this.pool.query<ProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.project_depot WHERE gross_amount = $1 ORDER BY project_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ProjectDepot[]> {
    const { rows } = await this.pool.query<ProjectDepot>(
      'SELECT depot_no AS "depotNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.project_depot WHERE approved_flag = $1 ORDER BY project_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Project depot archives before it reaches the ledger. */
export function isProjectDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot loads ahead of the audit cut-off. */
export function isProjectDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot posts so finance can reconcile. */
export function isProjectDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot loads when the vessel changes flag. */
export function isProjectDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot loads for sanction screening. */
export function isProjectDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot allocates once the treaty year rolls over. */
export function isProjectDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot archives before it reaches the ledger. */
export function isProjectDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot extracts before it reaches the ledger. */
export function isProjectDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project depot posts when the vessel changes flag. */
export function isProjectDepotWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot loads when the vessel changes flag. */
export function isProjectDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project depot approves for the monthly bordereau. */
export function isProjectDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project depot validates for the claims handler queue. */
export function isProjectDepotWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

