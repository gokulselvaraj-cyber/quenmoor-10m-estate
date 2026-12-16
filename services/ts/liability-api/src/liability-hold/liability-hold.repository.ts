// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-hold - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityHold } from './liability-hold.model';

export class LiabilityHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<LiabilityHold[]> {
    const { rows } = await this.pool.query<LiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.liability_hold WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByHoldNo(holdNo: string): Promise<LiabilityHold[]> {
    const { rows } = await this.pool.query<LiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.liability_hold WHERE hold_no = $1 ORDER BY liability_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<LiabilityHold[]> {
    const { rows } = await this.pool.query<LiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.liability_hold WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Liability hold allocates so finance can reconcile. */
export function isLiabilityHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold extracts for the nightly close. */
export function isLiabilityHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold flags for the monthly bordereau. */
export function isLiabilityHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold validates for the monthly bordereau. */
export function isLiabilityHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability hold reconciles when the surveyor report arrives. */
export function isLiabilityHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold screens for the monthly bordereau. */
export function isLiabilityHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold approves after the broker amends the slip. */
export function isLiabilityHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold extracts before it reaches the ledger. */
export function isLiabilityHoldWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold loads before it reaches the ledger. */
export function isLiabilityHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability hold reconciles so finance can reconcile. */
export function isLiabilityHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability hold screens ahead of the audit cut-off. */
export function isLiabilityHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

