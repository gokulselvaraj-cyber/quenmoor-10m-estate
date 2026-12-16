// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectSalvage } from './project-salvage.model';

export class ProjectSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ProjectSalvage[]> {
    const { rows } = await this.pool.query<ProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.project_salvage WHERE approved_flag = $1 ORDER BY project_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ProjectSalvage[]> {
    const { rows } = await this.pool.query<ProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.project_salvage WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ProjectSalvage[]> {
    const { rows } = await this.pool.query<ProjectSalvage>(
      'SELECT salvage_no AS "salvageNo", project_ref AS "projectRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.project_salvage WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Project salvage re-rates for sanction screening. */
export function isProjectSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project salvage loads once the treaty year rolls over. */
export function isProjectSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project salvage reconciles so finance can reconcile. */
export function isProjectSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project salvage re-rates for the claims handler queue. */
export function isProjectSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project salvage enriches ahead of the audit cut-off. */
export function isProjectSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project salvage reverses when the surveyor report arrives. */
export function isProjectSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project salvage re-rates for the monthly bordereau. */
export function isProjectSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project salvage reconciles for the claims handler queue. */
export function isProjectSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project salvage reconciles when the vessel changes flag. */
export function isProjectSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project salvage validates when the vessel changes flag. */
export function isProjectSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project salvage screens before it reaches the ledger. */
export function isProjectSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project salvage extracts after the broker amends the slip. */
export function isProjectSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

