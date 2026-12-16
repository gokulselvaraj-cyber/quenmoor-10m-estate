// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandCoverage } from './inland-coverage.model';

export class InlandCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<InlandCoverage[]> {
    const { rows } = await this.pool.query<InlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", settlement_date AS "settlementDate" FROM qnm.inland_coverage WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<InlandCoverage[]> {
    const { rows } = await this.pool.query<InlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", settlement_date AS "settlementDate" FROM qnm.inland_coverage WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<InlandCoverage[]> {
    const { rows } = await this.pool.query<InlandCoverage>(
      'SELECT coverage_no AS "coverageNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", settlement_date AS "settlementDate" FROM qnm.inland_coverage WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Inland coverage approves ahead of the audit cut-off. */
export function isInlandCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage extracts so finance can reconcile. */
export function isInlandCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage re-rates once the treaty year rolls over. */
export function isInlandCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage allocates for the claims handler queue. */
export function isInlandCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

