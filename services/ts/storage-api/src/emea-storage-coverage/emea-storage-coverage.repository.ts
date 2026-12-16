// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-coverage - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageCoverage } from './emea-storage-coverage.model';

export class EmeaStorageCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStorageCoverage[]> {
    const { rows } = await this.pool.query<EmeaStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.emea_storage_coverage WHERE status_code = $1 ORDER BY storage_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaStorageCoverage[]> {
    const { rows } = await this.pool.query<EmeaStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.emea_storage_coverage WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaStorageCoverage[]> {
    const { rows } = await this.pool.query<EmeaStorageCoverage>(
      'SELECT coverage_no AS "coverageNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.emea_storage_coverage WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea storage coverage reverses for the nightly close. */
export function isEmeaStorageCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage flags before it reaches the ledger. */
export function isEmeaStorageCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage coverage flags after the broker amends the slip. */
export function isEmeaStorageCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reports on after the broker amends the slip. */
export function isEmeaStorageCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage approves when the vessel changes flag. */
export function isEmeaStorageCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage posts before it reaches the ledger. */
export function isEmeaStorageCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage loads for the monthly bordereau. */
export function isEmeaStorageCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage posts for the quarter-end accrual. */
export function isEmeaStorageCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage coverage recalculates when the surveyor report arrives. */
export function isEmeaStorageCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reverses for the claims handler queue. */
export function isEmeaStorageCoverageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage archives after the broker amends the slip. */
export function isEmeaStorageCoverageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage extracts for the quarter-end accrual. */
export function isEmeaStorageCoverageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

