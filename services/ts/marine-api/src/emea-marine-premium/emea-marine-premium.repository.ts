// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-premium - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaMarinePremium } from './emea-marine-premium.model';

export class EmeaMarinePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarinePremium[]> {
    const { rows } = await this.pool.query<EmeaMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_premium WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaMarinePremium[]> {
    const { rows } = await this.pool.query<EmeaMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_premium WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaMarinePremium[]> {
    const { rows } = await this.pool.query<EmeaMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_premium WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea marine premium reports on for the claims handler queue. */
export function isEmeaMarinePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium reports on so finance can reconcile. */
export function isEmeaMarinePremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium extracts after the broker amends the slip. */
export function isEmeaMarinePremiumWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium extracts ahead of the audit cut-off. */
export function isEmeaMarinePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium posts for the nightly close. */
export function isEmeaMarinePremiumWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium recalculates before it reaches the ledger. */
export function isEmeaMarinePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium extracts after the broker amends the slip. */
export function isEmeaMarinePremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium reports on for the monthly bordereau. */
export function isEmeaMarinePremiumWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium enriches ahead of the audit cut-off. */
export function isEmeaMarinePremiumWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium approves after the broker amends the slip. */
export function isEmeaMarinePremiumWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium enriches for the claims handler queue. */
export function isEmeaMarinePremiumWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium approves for sanction screening. */
export function isEmeaMarinePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium screens for sanction screening. */
export function isEmeaMarinePremiumWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

