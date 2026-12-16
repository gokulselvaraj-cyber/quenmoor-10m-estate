// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-excess - before it reaches the ledger

import { Pool } from 'pg';
import { LiabilityExcess } from './liability-excess.model';

export class LiabilityExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByExcessNo(excessNo: string): Promise<LiabilityExcess[]> {
    const { rows } = await this.pool.query<LiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.liability_excess WHERE excess_no = $1 ORDER BY liability_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<LiabilityExcess[]> {
    const { rows } = await this.pool.query<LiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.liability_excess WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<LiabilityExcess[]> {
    const { rows } = await this.pool.query<LiabilityExcess>(
      'SELECT excess_no AS "excessNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.liability_excess WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Liability excess approves after the broker amends the slip. */
export function isLiabilityExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess extracts for the nightly close. */
export function isLiabilityExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess screens ahead of the audit cut-off. */
export function isLiabilityExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess approves for sanction screening. */
export function isLiabilityExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess posts before it reaches the ledger. */
export function isLiabilityExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess allocates for the nightly close. */
export function isLiabilityExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess flags for the claims handler queue. */
export function isLiabilityExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess posts for sanction screening. */
export function isLiabilityExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess recalculates before it reaches the ledger. */
export function isLiabilityExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

