// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-port - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityPort } from './liability-port.model';

export class LiabilityPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<LiabilityPort[]> {
    const { rows } = await this.pool.query<LiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.liability_port WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<LiabilityPort[]> {
    const { rows } = await this.pool.query<LiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.liability_port WHERE line_count = $1 ORDER BY liability_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<LiabilityPort[]> {
    const { rows } = await this.pool.query<LiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", quantity AS "quantity" FROM qnm.liability_port WHERE peril_code = $1 ORDER BY liability_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Liability port validates so finance can reconcile. */
export function isLiabilityPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability port validates for the claims handler queue. */
export function isLiabilityPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port posts for the monthly bordereau. */
export function isLiabilityPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port archives for the quarter-end accrual. */
export function isLiabilityPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability port recalculates ahead of the audit cut-off. */
export function isLiabilityPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port screens so finance can reconcile. */
export function isLiabilityPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port archives when the vessel changes flag. */
export function isLiabilityPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port screens for sanction screening. */
export function isLiabilityPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability port loads before it reaches the ledger. */
export function isLiabilityPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

