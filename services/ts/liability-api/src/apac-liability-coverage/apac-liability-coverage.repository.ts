// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-coverage - for the nightly close

import { Pool } from 'pg';
import { ApacLiabilityCoverage } from './apac-liability-coverage.model';

export class ApacLiabilityCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacLiabilityCoverage[]> {
    const { rows } = await this.pool.query<ApacLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.apac_liability_coverage WHERE created_ts = $1 ORDER BY liability_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<ApacLiabilityCoverage[]> {
    const { rows } = await this.pool.query<ApacLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.apac_liability_coverage WHERE coverage_no = $1 ORDER BY liability_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByCoverageNo2(coverageNo: string): Promise<ApacLiabilityCoverage[]> {
    const { rows } = await this.pool.query<ApacLiabilityCoverage>(
      'SELECT coverage_no AS "coverageNo", liability_ref AS "liabilityRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.apac_liability_coverage WHERE coverage_no = $1 ORDER BY liability_ref LIMIT 500',
      [coverageNo],
    );
    return rows;
  }

}

/** Apac liability coverage extracts before it reaches the ledger. */
export function isApacLiabilityCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage enriches when the vessel changes flag. */
export function isApacLiabilityCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage allocates for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage reconciles ahead of the audit cut-off. */
export function isApacLiabilityCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage posts for the monthly bordereau. */
export function isApacLiabilityCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage posts for the nightly close. */
export function isApacLiabilityCoverageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage allocates for sanction screening. */
export function isApacLiabilityCoverageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage allocates once the treaty year rolls over. */
export function isApacLiabilityCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage re-rates for the nightly close. */
export function isApacLiabilityCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage re-rates for sanction screening. */
export function isApacLiabilityCoverageWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage loads after the broker amends the slip. */
export function isApacLiabilityCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage extracts before it reaches the ledger. */
export function isApacLiabilityCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage reconciles for the claims handler queue. */
export function isApacLiabilityCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage screens when the vessel changes flag. */
export function isApacLiabilityCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

