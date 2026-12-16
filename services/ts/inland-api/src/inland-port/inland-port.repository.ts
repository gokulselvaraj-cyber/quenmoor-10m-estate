// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-port - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandPort } from './inland-port.model';

export class InlandPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<InlandPort[]> {
    const { rows } = await this.pool.query<InlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", remarks AS "remarks", updated_ts AS "updatedTs" FROM qnm.inland_port WHERE created_by = $1 ORDER BY inland_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<InlandPort[]> {
    const { rows } = await this.pool.query<InlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", remarks AS "remarks", updated_ts AS "updatedTs" FROM qnm.inland_port WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<InlandPort[]> {
    const { rows } = await this.pool.query<InlandPort>(
      'SELECT port_no AS "portNo", inland_ref AS "inlandRef", remarks AS "remarks", updated_ts AS "updatedTs" FROM qnm.inland_port WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Inland port allocates for sanction screening. */
export function isInlandPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port enriches once the treaty year rolls over. */
export function isInlandPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port loads for the quarter-end accrual. */
export function isInlandPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port extracts for the monthly bordereau. */
export function isInlandPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland port reconciles for sanction screening. */
export function isInlandPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port extracts so finance can reconcile. */
export function isInlandPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port flags ahead of the audit cut-off. */
export function isInlandPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland port reports on for the monthly bordereau. */
export function isInlandPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port re-rates for the claims handler queue. */
export function isInlandPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

