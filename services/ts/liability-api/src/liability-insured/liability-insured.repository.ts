// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-insured - once the treaty year rolls over

import { Pool } from 'pg';
import { LiabilityInsured } from './liability-insured.model';

export class LiabilityInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<LiabilityInsured[]> {
    const { rows } = await this.pool.query<LiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", status_code AS "statusCode", treaty_ref AS "treatyRef" FROM qnm.liability_insured WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByInsuredNo(insuredNo: string): Promise<LiabilityInsured[]> {
    const { rows } = await this.pool.query<LiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", status_code AS "statusCode", treaty_ref AS "treatyRef" FROM qnm.liability_insured WHERE insured_no = $1 ORDER BY liability_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<LiabilityInsured[]> {
    const { rows } = await this.pool.query<LiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", status_code AS "statusCode", treaty_ref AS "treatyRef" FROM qnm.liability_insured WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Liability insured loads once the treaty year rolls over. */
export function isLiabilityInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured reconciles once the treaty year rolls over. */
export function isLiabilityInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured reports on ahead of the audit cut-off. */
export function isLiabilityInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured loads once the treaty year rolls over. */
export function isLiabilityInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability insured flags so finance can reconcile. */
export function isLiabilityInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability insured loads for the nightly close. */
export function isLiabilityInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured posts before it reaches the ledger. */
export function isLiabilityInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured reverses for the nightly close. */
export function isLiabilityInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured allocates before it reaches the ledger. */
export function isLiabilityInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured screens ahead of the audit cut-off. */
export function isLiabilityInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

