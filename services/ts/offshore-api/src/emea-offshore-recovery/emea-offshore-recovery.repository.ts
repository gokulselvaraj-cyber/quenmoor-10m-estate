// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreRecovery } from './emea-offshore-recovery.model';

export class EmeaOffshoreRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaOffshoreRecovery[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_offshore_recovery WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaOffshoreRecovery[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_offshore_recovery WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaOffshoreRecovery[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_offshore_recovery WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea offshore recovery validates for sanction screening. */
export function isEmeaOffshoreRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery flags for the nightly close. */
export function isEmeaOffshoreRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery extracts ahead of the audit cut-off. */
export function isEmeaOffshoreRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery flags for sanction screening. */
export function isEmeaOffshoreRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery archives once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery archives so finance can reconcile. */
export function isEmeaOffshoreRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

