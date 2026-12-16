// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-allocation - for sanction screening

import { Pool } from 'pg';
import { ReinsuranceAllocation } from './reinsurance-allocation.model';

export class ReinsuranceAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<ReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", line_count AS "lineCount" FROM qnm.reinsurance_allocation WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<ReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", line_count AS "lineCount" FROM qnm.reinsurance_allocation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<ReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", line_count AS "lineCount" FROM qnm.reinsurance_allocation WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Reinsurance allocation enriches after the broker amends the slip. */
export function isReinsuranceAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation recalculates when the surveyor report arrives. */
export function isReinsuranceAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation posts ahead of the audit cut-off. */
export function isReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation recalculates for the nightly close. */
export function isReinsuranceAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation approves ahead of the audit cut-off. */
export function isReinsuranceAllocationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation re-rates so finance can reconcile. */
export function isReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation screens for the claims handler queue. */
export function isReinsuranceAllocationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation extracts for the quarter-end accrual. */
export function isReinsuranceAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

