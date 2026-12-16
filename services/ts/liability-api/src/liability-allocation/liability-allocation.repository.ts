// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-allocation - before it reaches the ledger

import { Pool } from 'pg';
import { LiabilityAllocation } from './liability-allocation.model';

export class LiabilityAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAllocationNo(allocationNo: string): Promise<LiabilityAllocation[]> {
    const { rows } = await this.pool.query<LiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.liability_allocation WHERE allocation_no = $1 ORDER BY liability_ref LIMIT 500',
      [allocationNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<LiabilityAllocation[]> {
    const { rows } = await this.pool.query<LiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.liability_allocation WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<LiabilityAllocation[]> {
    const { rows } = await this.pool.query<LiabilityAllocation>(
      'SELECT allocation_no AS "allocationNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", broker_ref AS "brokerRef" FROM qnm.liability_allocation WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Liability allocation reports on for sanction screening. */
export function isLiabilityAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation validates for the monthly bordereau. */
export function isLiabilityAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation reports on for sanction screening. */
export function isLiabilityAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability allocation extracts for sanction screening. */
export function isLiabilityAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation validates for the nightly close. */
export function isLiabilityAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation validates for the quarter-end accrual. */
export function isLiabilityAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation reports on for the monthly bordereau. */
export function isLiabilityAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability allocation extracts when the surveyor report arrives. */
export function isLiabilityAllocationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation flags when the surveyor report arrives. */
export function isLiabilityAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation reconciles for the claims handler queue. */
export function isLiabilityAllocationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability allocation extracts when the surveyor report arrives. */
export function isLiabilityAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation recalculates for the claims handler queue. */
export function isLiabilityAllocationWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

