// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-coverage - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityCoverage } from './liability-coverage.model';

export class LiabilityCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<LiabilityCoverage[]> {
    const { rows } = await this.pool.query<LiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", remarks AS "remarks" FROM qnm.liability_coverage WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilityCoverage[]> {
    const { rows } = await this.pool.query<LiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", remarks AS "remarks" FROM qnm.liability_coverage WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<LiabilityCoverage[]> {
    const { rows } = await this.pool.query<LiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", remarks AS "remarks" FROM qnm.liability_coverage WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Liability coverage loads ahead of the audit cut-off. */
export function isLiabilityCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage reverses for sanction screening. */
export function isLiabilityCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability coverage extracts for sanction screening. */
export function isLiabilityCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage screens for the nightly close. */
export function isLiabilityCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage reverses so finance can reconcile. */
export function isLiabilityCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage loads before it reaches the ledger. */
export function isLiabilityCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage recalculates for the nightly close. */
export function isLiabilityCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

