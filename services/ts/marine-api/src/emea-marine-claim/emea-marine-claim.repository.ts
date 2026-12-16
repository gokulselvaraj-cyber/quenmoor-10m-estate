// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-claim - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarineClaim } from './emea-marine-claim.model';

export class EmeaMarineClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaMarineClaim[]> {
    const { rows } = await this.pool.query<EmeaMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", quantity AS "quantity" FROM qnm.emea_marine_claim WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarineClaim[]> {
    const { rows } = await this.pool.query<EmeaMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", quantity AS "quantity" FROM qnm.emea_marine_claim WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaMarineClaim[]> {
    const { rows } = await this.pool.query<EmeaMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", quantity AS "quantity" FROM qnm.emea_marine_claim WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea marine claim extracts when the surveyor report arrives. */
export function isEmeaMarineClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim re-rates after the broker amends the slip. */
export function isEmeaMarineClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim screens once the treaty year rolls over. */
export function isEmeaMarineClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim flags for the quarter-end accrual. */
export function isEmeaMarineClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim approves ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim loads ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim archives so finance can reconcile. */
export function isEmeaMarineClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim reverses ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim recalculates for the claims handler queue. */
export function isEmeaMarineClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

