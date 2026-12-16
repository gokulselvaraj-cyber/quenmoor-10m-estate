// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-coverage - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineCoverage } from './emea-marine-coverage.model';

export class EmeaMarineCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaMarineCoverage[]> {
    const { rows } = await this.pool.query<EmeaMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.emea_marine_coverage WHERE container_count = $1 ORDER BY marine_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaMarineCoverage[]> {
    const { rows } = await this.pool.query<EmeaMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.emea_marine_coverage WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaMarineCoverage[]> {
    const { rows } = await this.pool.query<EmeaMarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.emea_marine_coverage WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea marine coverage screens once the treaty year rolls over. */
export function isEmeaMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage recalculates for sanction screening. */
export function isEmeaMarineCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine coverage allocates for the quarter-end accrual. */
export function isEmeaMarineCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage reverses for the claims handler queue. */
export function isEmeaMarineCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage re-rates for the quarter-end accrual. */
export function isEmeaMarineCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage re-rates for the claims handler queue. */
export function isEmeaMarineCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage reverses ahead of the audit cut-off. */
export function isEmeaMarineCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage archives when the vessel changes flag. */
export function isEmeaMarineCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine coverage reverses when the surveyor report arrives. */
export function isEmeaMarineCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage loads ahead of the audit cut-off. */
export function isEmeaMarineCoverageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage allocates once the treaty year rolls over. */
export function isEmeaMarineCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

