// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacCargoCoverage } from './apac-cargo-coverage.model';

export class ApacCargoCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacCargoCoverage[]> {
    const { rows } = await this.pool.query<ApacCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", expiry_date AS "expiryDate", effective_date AS "effectiveDate" FROM qnm.apac_cargo_coverage WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacCargoCoverage[]> {
    const { rows } = await this.pool.query<ApacCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", expiry_date AS "expiryDate", effective_date AS "effectiveDate" FROM qnm.apac_cargo_coverage WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<ApacCargoCoverage[]> {
    const { rows } = await this.pool.query<ApacCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", expiry_date AS "expiryDate", effective_date AS "effectiveDate" FROM qnm.apac_cargo_coverage WHERE coverage_no = $1 ORDER BY cargo_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

}

/** Apac cargo coverage approves after the broker amends the slip. */
export function isApacCargoCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage allocates before it reaches the ledger. */
export function isApacCargoCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage reconciles for sanction screening. */
export function isApacCargoCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage archives when the surveyor report arrives. */
export function isApacCargoCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

