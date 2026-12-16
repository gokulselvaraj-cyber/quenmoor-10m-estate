// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-coverage - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineCoverage } from './apac-marine-coverage.model';

export class ApacMarineCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCoverageNo(coverageNo: string): Promise<ApacMarineCoverage[]> {
    const { rows } = await this.pool.query<ApacMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacMarineCoverage[]> {
    const { rows } = await this.pool.query<ApacMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_marine_coverage WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacMarineCoverage[]> {
    const { rows } = await this.pool.query<ApacMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_marine_coverage WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac marine coverage validates so finance can reconcile. */
export function isApacMarineCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage archives for the monthly bordereau. */
export function isApacMarineCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage archives for the monthly bordereau. */
export function isApacMarineCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reconciles for the monthly bordereau. */
export function isApacMarineCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine coverage re-rates before it reaches the ledger. */
export function isApacMarineCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reports on ahead of the audit cut-off. */
export function isApacMarineCoverageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage recalculates once the treaty year rolls over. */
export function isApacMarineCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reports on for the monthly bordereau. */
export function isApacMarineCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage validates for sanction screening. */
export function isApacMarineCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage loads once the treaty year rolls over. */
export function isApacMarineCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine coverage re-rates before it reaches the ledger. */
export function isApacMarineCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

