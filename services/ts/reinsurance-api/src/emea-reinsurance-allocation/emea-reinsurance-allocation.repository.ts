// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-allocation - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceAllocation } from './emea-reinsurance-allocation.model';

export class EmeaReinsuranceAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_reinsurance_allocation WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_reinsurance_allocation WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceAllocation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAllocation>(
      'SELECT allocation_no AS "allocationNo", reinsurance_ref AS "reinsuranceRef", treaty_ref AS "treatyRef", created_by AS "createdBy" FROM qnm.emea_reinsurance_allocation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Emea reinsurance allocation recalculates for sanction screening. */
export function isEmeaReinsuranceAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation screens when the vessel changes flag. */
export function isEmeaReinsuranceAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation archives for the claims handler queue. */
export function isEmeaReinsuranceAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation approves when the vessel changes flag. */
export function isEmeaReinsuranceAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reports on so finance can reconcile. */
export function isEmeaReinsuranceAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reconciles for the quarter-end accrual. */
export function isEmeaReinsuranceAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation flags when the vessel changes flag. */
export function isEmeaReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation posts after the broker amends the slip. */
export function isEmeaReinsuranceAllocationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation recalculates before it reaches the ledger. */
export function isEmeaReinsuranceAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

