// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-allocation - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectAllocation } from './emea-project-allocation.model';

export class EmeaProjectAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaProjectAllocation[]> {
    const { rows } = await this.pool.query<EmeaProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.emea_project_allocation WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaProjectAllocation[]> {
    const { rows } = await this.pool.query<EmeaProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.emea_project_allocation WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectAllocation[]> {
    const { rows } = await this.pool.query<EmeaProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.emea_project_allocation WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project allocation reverses before it reaches the ledger. */
export function isEmeaProjectAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation reconciles so finance can reconcile. */
export function isEmeaProjectAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on so finance can reconcile. */
export function isEmeaProjectAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation approves so finance can reconcile. */
export function isEmeaProjectAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on when the vessel changes flag. */
export function isEmeaProjectAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation extracts for the quarter-end accrual. */
export function isEmeaProjectAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on after the broker amends the slip. */
export function isEmeaProjectAllocationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation reverses so finance can reconcile. */
export function isEmeaProjectAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation loads for the quarter-end accrual. */
export function isEmeaProjectAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

