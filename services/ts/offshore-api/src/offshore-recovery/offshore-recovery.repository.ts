// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-recovery - for the monthly bordereau

import { Pool } from 'pg';
import { OffshoreRecovery } from './offshore-recovery.model';

export class OffshoreRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<OffshoreRecovery[]> {
    const { rows } = await this.pool.query<OffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", container_count AS "containerCount" FROM qnm.offshore_recovery WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshoreRecovery[]> {
    const { rows } = await this.pool.query<OffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", container_count AS "containerCount" FROM qnm.offshore_recovery WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<OffshoreRecovery[]> {
    const { rows } = await this.pool.query<OffshoreRecovery>(
      'SELECT recovery_no AS "recoveryNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", container_count AS "containerCount" FROM qnm.offshore_recovery WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Offshore recovery allocates when the vessel changes flag. */
export function isOffshoreRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery approves so finance can reconcile. */
export function isOffshoreRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles once the treaty year rolls over. */
export function isOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles after the broker amends the slip. */
export function isOffshoreRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery archives for the monthly bordereau. */
export function isOffshoreRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery extracts for the nightly close. */
export function isOffshoreRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on for the claims handler queue. */
export function isOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery archives for the quarter-end accrual. */
export function isOffshoreRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery approves so finance can reconcile. */
export function isOffshoreRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery allocates when the surveyor report arrives. */
export function isOffshoreRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery loads for sanction screening. */
export function isOffshoreRecoveryWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

