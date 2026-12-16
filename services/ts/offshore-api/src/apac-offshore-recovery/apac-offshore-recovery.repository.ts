// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-recovery - after the broker amends the slip

import { Pool } from 'pg';
import { ApacOffshoreRecovery } from './apac-offshore-recovery.model';

export class ApacOffshoreRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacOffshoreRecovery[]> {
    const { rows } = await this.pool.query<ApacOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_recovery WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacOffshoreRecovery[]> {
    const { rows } = await this.pool.query<ApacOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_recovery WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacOffshoreRecovery[]> {
    const { rows } = await this.pool.query<ApacOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_recovery WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac offshore recovery recalculates for the monthly bordereau. */
export function isApacOffshoreRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery validates when the vessel changes flag. */
export function isApacOffshoreRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery posts for the quarter-end accrual. */
export function isApacOffshoreRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery archives ahead of the audit cut-off. */
export function isApacOffshoreRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery posts before it reaches the ledger. */
export function isApacOffshoreRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery approves so finance can reconcile. */
export function isApacOffshoreRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery validates for sanction screening. */
export function isApacOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery recalculates for sanction screening. */
export function isApacOffshoreRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery validates when the vessel changes flag. */
export function isApacOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

