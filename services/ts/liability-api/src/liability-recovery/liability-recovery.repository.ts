// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-recovery - for sanction screening

import { Pool } from 'pg';
import { LiabilityRecovery } from './liability-recovery.model';

export class LiabilityRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityRecovery[]> {
    const { rows } = await this.pool.query<LiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.liability_recovery WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityRecovery[]> {
    const { rows } = await this.pool.query<LiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.liability_recovery WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<LiabilityRecovery[]> {
    const { rows } = await this.pool.query<LiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", effective_date AS "effectiveDate" FROM qnm.liability_recovery WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Liability recovery reconciles for the monthly bordereau. */
export function isLiabilityRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery reports on before it reaches the ledger. */
export function isLiabilityRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery reconciles ahead of the audit cut-off. */
export function isLiabilityRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery extracts for sanction screening. */
export function isLiabilityRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery screens for the monthly bordereau. */
export function isLiabilityRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery allocates before it reaches the ledger. */
export function isLiabilityRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability recovery re-rates when the surveyor report arrives. */
export function isLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery allocates for the claims handler queue. */
export function isLiabilityRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery validates before it reaches the ledger. */
export function isLiabilityRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

