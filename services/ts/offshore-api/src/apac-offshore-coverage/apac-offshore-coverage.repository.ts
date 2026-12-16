// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-coverage - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreCoverage } from './apac-offshore-coverage.model';

export class ApacOffshoreCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCoverageNo(coverageNo: string): Promise<ApacOffshoreCoverage[]> {
    const { rows } = await this.pool.query<ApacOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.apac_offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByCoverageNo2(coverageNo: string): Promise<ApacOffshoreCoverage[]> {
    const { rows } = await this.pool.query<ApacOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.apac_offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacOffshoreCoverage[]> {
    const { rows } = await this.pool.query<ApacOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.apac_offshore_coverage WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac offshore coverage validates when the surveyor report arrives. */
export function isApacOffshoreCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage reports on for the monthly bordereau. */
export function isApacOffshoreCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage validates for the claims handler queue. */
export function isApacOffshoreCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage screens once the treaty year rolls over. */
export function isApacOffshoreCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage reverses for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage archives before it reaches the ledger. */
export function isApacOffshoreCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage enriches ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage re-rates ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage recalculates once the treaty year rolls over. */
export function isApacOffshoreCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage validates for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage validates ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

