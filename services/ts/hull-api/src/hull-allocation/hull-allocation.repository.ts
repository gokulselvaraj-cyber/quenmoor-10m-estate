// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-allocation - for the monthly bordereau

import { Pool } from 'pg';
import { HullAllocation } from './hull-allocation.model';

export class HullAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullAllocation[]> {
    const { rows } = await this.pool.query<HullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.hull_allocation WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<HullAllocation[]> {
    const { rows } = await this.pool.query<HullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.hull_allocation WHERE priority = $1 ORDER BY hull_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<HullAllocation[]> {
    const { rows } = await this.pool.query<HullAllocation>(
      'SELECT allocation_no AS "allocationNo", hull_ref AS "hullRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.hull_allocation WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Hull allocation flags after the broker amends the slip. */
export function isHullAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation posts so finance can reconcile. */
export function isHullAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation validates before it reaches the ledger. */
export function isHullAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation loads for the quarter-end accrual. */
export function isHullAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation screens once the treaty year rolls over. */
export function isHullAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull allocation approves when the surveyor report arrives. */
export function isHullAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull allocation reconciles when the vessel changes flag. */
export function isHullAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull allocation loads ahead of the audit cut-off. */
export function isHullAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

