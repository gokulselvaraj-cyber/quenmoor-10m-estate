// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-hold - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectHold } from './project-hold.model';

export class ProjectHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ProjectHold[]> {
    const { rows } = await this.pool.query<ProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.project_hold WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectHold[]> {
    const { rows } = await this.pool.query<ProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.project_hold WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectHold[]> {
    const { rows } = await this.pool.query<ProjectHold>(
      'SELECT hold_no AS "holdNo", project_ref AS "projectRef", settlement_date AS "settlementDate", priority AS "priority" FROM qnm.project_hold WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Project hold approves for the monthly bordereau. */
export function isProjectHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project hold approves for the quarter-end accrual. */
export function isProjectHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project hold reverses ahead of the audit cut-off. */
export function isProjectHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project hold extracts after the broker amends the slip. */
export function isProjectHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold screens once the treaty year rolls over. */
export function isProjectHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project hold reverses so finance can reconcile. */
export function isProjectHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project hold loads when the vessel changes flag. */
export function isProjectHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold approves for the claims handler queue. */
export function isProjectHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project hold extracts ahead of the audit cut-off. */
export function isProjectHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project hold reports on for the monthly bordereau. */
export function isProjectHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

