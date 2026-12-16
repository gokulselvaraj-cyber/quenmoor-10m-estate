// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-coverage - before it reaches the ledger

import { Pool } from 'pg';
import { MarineCoverage } from './marine-coverage.model';

export class MarineCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<MarineCoverage[]> {
    const { rows } = await this.pool.query<MarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.marine_coverage WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarineCoverage[]> {
    const { rows } = await this.pool.query<MarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.marine_coverage WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineCoverage[]> {
    const { rows } = await this.pool.query<MarineCoverage>(
      'SELECT coverage_no AS "coverageNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.marine_coverage WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Marine coverage re-rates when the vessel changes flag. */
export function isMarineCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage approves for the quarter-end accrual. */
export function isMarineCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage screens for the quarter-end accrual. */
export function isMarineCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage reconciles after the broker amends the slip. */
export function isMarineCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage archives ahead of the audit cut-off. */
export function isMarineCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage reconciles once the treaty year rolls over. */
export function isMarineCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage reports on for the monthly bordereau. */
export function isMarineCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage re-rates for the claims handler queue. */
export function isMarineCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage posts ahead of the audit cut-off. */
export function isMarineCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage flags before it reaches the ledger. */
export function isMarineCoverageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage posts for the monthly bordereau. */
export function isMarineCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates for the quarter-end accrual. */
export function isMarineCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage enriches before it reaches the ledger. */
export function isMarineCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

