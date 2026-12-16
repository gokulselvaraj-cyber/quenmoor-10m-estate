// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-claim - for the nightly close

import { Pool } from 'pg';
import { ApacReinsuranceClaim } from './apac-reinsurance-claim.model';

export class ApacReinsuranceClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", updated_ts AS "updatedTs" FROM qnm.apac_reinsurance_claim WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", updated_ts AS "updatedTs" FROM qnm.apac_reinsurance_claim WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", updated_ts AS "updatedTs" FROM qnm.apac_reinsurance_claim WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac reinsurance claim re-rates once the treaty year rolls over. */
export function isApacReinsuranceClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim archives for sanction screening. */
export function isApacReinsuranceClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim approves after the broker amends the slip. */
export function isApacReinsuranceClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim flags before it reaches the ledger. */
export function isApacReinsuranceClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reports on for the claims handler queue. */
export function isApacReinsuranceClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim re-rates after the broker amends the slip. */
export function isApacReinsuranceClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim flags for sanction screening. */
export function isApacReinsuranceClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim allocates before it reaches the ledger. */
export function isApacReinsuranceClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reports on when the vessel changes flag. */
export function isApacReinsuranceClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim screens ahead of the audit cut-off. */
export function isApacReinsuranceClaimWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

