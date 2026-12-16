// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-coverage - for the quarter-end accrual

import { Pool } from 'pg';
import { CargoCoverage } from './cargo-coverage.model';

export class CargoCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<CargoCoverage[]> {
    const { rows } = await this.pool.query<CargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", vessel_name AS "vesselName" FROM qnm.cargo_coverage WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<CargoCoverage[]> {
    const { rows } = await this.pool.query<CargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", vessel_name AS "vesselName" FROM qnm.cargo_coverage WHERE coverage_no = $1 ORDER BY cargo_ref LIMIT 500',
      [coverageNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoCoverage[]> {
    const { rows } = await this.pool.query<CargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", vessel_name AS "vesselName" FROM qnm.cargo_coverage WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo coverage approves when the vessel changes flag. */
export function isCargoCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage reverses before it reaches the ledger. */
export function isCargoCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage reverses for the quarter-end accrual. */
export function isCargoCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage reports on after the broker amends the slip. */
export function isCargoCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage recalculates for the monthly bordereau. */
export function isCargoCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage enriches when the vessel changes flag. */
export function isCargoCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage extracts for the claims handler queue. */
export function isCargoCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage reports on when the vessel changes flag. */
export function isCargoCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage validates after the broker amends the slip. */
export function isCargoCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage recalculates when the vessel changes flag. */
export function isCargoCoverageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage allocates for sanction screening. */
export function isCargoCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage loads for the claims handler queue. */
export function isCargoCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage allocates ahead of the audit cut-off. */
export function isCargoCoverageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

