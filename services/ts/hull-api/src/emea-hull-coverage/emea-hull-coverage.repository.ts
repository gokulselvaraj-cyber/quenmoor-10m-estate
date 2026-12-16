// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-coverage - for the nightly close

import { Pool } from 'pg';
import { EmeaHullCoverage } from './emea-hull-coverage.model';

export class EmeaHullCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaHullCoverage[]> {
    const { rows } = await this.pool.query<EmeaHullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_coverage WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaHullCoverage[]> {
    const { rows } = await this.pool.query<EmeaHullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_coverage WHERE priority = $1 ORDER BY hull_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<EmeaHullCoverage[]> {
    const { rows } = await this.pool.query<EmeaHullCoverage>(
      'SELECT coverage_no AS "coverageNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_coverage WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea hull coverage validates for the nightly close. */
export function isEmeaHullCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage flags before it reaches the ledger. */
export function isEmeaHullCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage reconciles for the claims handler queue. */
export function isEmeaHullCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage reverses once the treaty year rolls over. */
export function isEmeaHullCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage screens ahead of the audit cut-off. */
export function isEmeaHullCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage reconciles for the monthly bordereau. */
export function isEmeaHullCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage validates for the claims handler queue. */
export function isEmeaHullCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage approves for sanction screening. */
export function isEmeaHullCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

