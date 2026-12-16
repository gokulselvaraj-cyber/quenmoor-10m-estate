// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-recovery - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaLiabilityRecovery } from './emea-liability-recovery.model';

export class EmeaLiabilityRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaLiabilityRecovery[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_liability_recovery WHERE peril_code = $1 ORDER BY liability_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaLiabilityRecovery[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_liability_recovery WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityRecovery[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_liability_recovery WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea liability recovery recalculates for the claims handler queue. */
export function isEmeaLiabilityRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability recovery flags when the surveyor report arrives. */
export function isEmeaLiabilityRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability recovery re-rates once the treaty year rolls over. */
export function isEmeaLiabilityRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery approves for the nightly close. */
export function isEmeaLiabilityRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery archives after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability recovery archives after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery flags when the surveyor report arrives. */
export function isEmeaLiabilityRecoveryWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery allocates ahead of the audit cut-off. */
export function isEmeaLiabilityRecoveryWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery flags for the nightly close. */
export function isEmeaLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability recovery reverses after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

