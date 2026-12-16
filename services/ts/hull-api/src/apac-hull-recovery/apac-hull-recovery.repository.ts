// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-recovery - for the claims handler queue

import { Pool } from 'pg';
import { ApacHullRecovery } from './apac-hull-recovery.model';

export class ApacHullRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacHullRecovery[]> {
    const { rows } = await this.pool.query<ApacHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", cargo_class AS "cargoClass" FROM qnm.apac_hull_recovery WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacHullRecovery[]> {
    const { rows } = await this.pool.query<ApacHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", cargo_class AS "cargoClass" FROM qnm.apac_hull_recovery WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<ApacHullRecovery[]> {
    const { rows } = await this.pool.query<ApacHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", cargo_class AS "cargoClass" FROM qnm.apac_hull_recovery WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Apac hull recovery loads for the nightly close. */
export function isApacHullRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery extracts after the broker amends the slip. */
export function isApacHullRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery enriches for the claims handler queue. */
export function isApacHullRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull recovery recalculates before it reaches the ledger. */
export function isApacHullRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

