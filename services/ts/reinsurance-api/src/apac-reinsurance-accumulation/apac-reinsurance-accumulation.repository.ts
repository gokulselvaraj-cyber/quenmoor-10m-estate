// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-accumulation - before it reaches the ledger

import { Pool } from 'pg';
import { ApacReinsuranceAccumulation } from './apac-reinsurance-accumulation.model';

export class ApacReinsuranceAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_accumulation WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_accumulation WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_reinsurance_accumulation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Apac reinsurance accumulation approves ahead of the audit cut-off. */
export function isApacReinsuranceAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation allocates when the surveyor report arrives. */
export function isApacReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation loads ahead of the audit cut-off. */
export function isApacReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation allocates for the nightly close. */
export function isApacReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation recalculates so finance can reconcile. */
export function isApacReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation validates when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation validates for the quarter-end accrual. */
export function isApacReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation loads when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation archives for sanction screening. */
export function isApacReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reverses once the treaty year rolls over. */
export function isApacReinsuranceAccumulationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation re-rates for the nightly close. */
export function isApacReinsuranceAccumulationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

