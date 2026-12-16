// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-coverage - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreCoverage } from './emea-offshore-coverage.model';

export class EmeaOffshoreCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaOffshoreCoverage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_offshore_coverage WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaOffshoreCoverage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_offshore_coverage WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaOffshoreCoverage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCoverage>(
      'SELECT coverage_no AS "coverageNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.emea_offshore_coverage WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea offshore coverage loads when the vessel changes flag. */
export function isEmeaOffshoreCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage re-rates once the treaty year rolls over. */
export function isEmeaOffshoreCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage loads before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage recalculates so finance can reconcile. */
export function isEmeaOffshoreCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage recalculates for the quarter-end accrual. */
export function isEmeaOffshoreCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage reconciles for the quarter-end accrual. */
export function isEmeaOffshoreCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage approves once the treaty year rolls over. */
export function isEmeaOffshoreCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage archives for the monthly bordereau. */
export function isEmeaOffshoreCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage approves when the surveyor report arrives. */
export function isEmeaOffshoreCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

