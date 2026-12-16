// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-recovery - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineRecovery } from './emea-marine-recovery.model';

export class EmeaMarineRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<EmeaMarineRecovery[]> {
    const { rows } = await this.pool.query<EmeaMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.emea_marine_recovery WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineRecovery[]> {
    const { rows } = await this.pool.query<EmeaMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.emea_marine_recovery WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaMarineRecovery[]> {
    const { rows } = await this.pool.query<EmeaMarineRecovery>(
      'SELECT recovery_no AS "recoveryNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", net_amount AS "netAmount" FROM qnm.emea_marine_recovery WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Emea marine recovery reverses for the quarter-end accrual. */
export function isEmeaMarineRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery loads ahead of the audit cut-off. */
export function isEmeaMarineRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine recovery allocates after the broker amends the slip. */
export function isEmeaMarineRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine recovery reverses before it reaches the ledger. */
export function isEmeaMarineRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery recalculates so finance can reconcile. */
export function isEmeaMarineRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

