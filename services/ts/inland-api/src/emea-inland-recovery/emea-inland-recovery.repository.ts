// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-recovery - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaInlandRecovery } from './emea-inland-recovery.model';

export class EmeaInlandRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaInlandRecovery[]> {
    const { rows } = await this.pool.query<EmeaInlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_recovery WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaInlandRecovery[]> {
    const { rows } = await this.pool.query<EmeaInlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_recovery WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaInlandRecovery[]> {
    const { rows } = await this.pool.query<EmeaInlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", net_amount AS "netAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_recovery WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea inland recovery posts for the nightly close. */
export function isEmeaInlandRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery approves after the broker amends the slip. */
export function isEmeaInlandRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery enriches for the claims handler queue. */
export function isEmeaInlandRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reports on for the claims handler queue. */
export function isEmeaInlandRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reconciles so finance can reconcile. */
export function isEmeaInlandRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reports on for sanction screening. */
export function isEmeaInlandRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery loads when the vessel changes flag. */
export function isEmeaInlandRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery approves ahead of the audit cut-off. */
export function isEmeaInlandRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery flags for the monthly bordereau. */
export function isEmeaInlandRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

