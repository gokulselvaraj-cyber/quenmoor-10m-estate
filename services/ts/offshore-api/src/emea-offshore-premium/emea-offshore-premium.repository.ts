// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-premium - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshorePremium } from './emea-offshore-premium.model';

export class EmeaOffshorePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaOffshorePremium[]> {
    const { rows } = await this.pool.query<EmeaOffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", net_amount AS "netAmount" FROM qnm.emea_offshore_premium WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaOffshorePremium[]> {
    const { rows } = await this.pool.query<EmeaOffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", net_amount AS "netAmount" FROM qnm.emea_offshore_premium WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaOffshorePremium[]> {
    const { rows } = await this.pool.query<EmeaOffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", net_amount AS "netAmount" FROM qnm.emea_offshore_premium WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea offshore premium recalculates for the monthly bordereau. */
export function isEmeaOffshorePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium allocates so finance can reconcile. */
export function isEmeaOffshorePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium flags when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium loads when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium flags when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium allocates once the treaty year rolls over. */
export function isEmeaOffshorePremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium approves when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium extracts when the vessel changes flag. */
export function isEmeaOffshorePremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium recalculates when the vessel changes flag. */
export function isEmeaOffshorePremiumWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium extracts before it reaches the ledger. */
export function isEmeaOffshorePremiumWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium reports on so finance can reconcile. */
export function isEmeaOffshorePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

