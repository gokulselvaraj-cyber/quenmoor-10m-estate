// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reconciliation - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineReconciliation } from './marine-reconciliation.model';

export class MarineReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<MarineReconciliation[]> {
    const { rows } = await this.pool.query<MarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.marine_reconciliation WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineReconciliation[]> {
    const { rows } = await this.pool.query<MarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.marine_reconciliation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<MarineReconciliation[]> {
    const { rows } = await this.pool.query<MarineReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", marine_ref AS "marineRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.marine_reconciliation WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Marine reconciliation recalculates for the claims handler queue. */
export function isMarineReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation loads after the broker amends the slip. */
export function isMarineReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation flags for the claims handler queue. */
export function isMarineReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation posts when the vessel changes flag. */
export function isMarineReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation extracts for the claims handler queue. */
export function isMarineReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation posts once the treaty year rolls over. */
export function isMarineReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reconciles for the monthly bordereau. */
export function isMarineReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation loads for the monthly bordereau. */
export function isMarineReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation allocates for the nightly close. */
export function isMarineReconciliationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

