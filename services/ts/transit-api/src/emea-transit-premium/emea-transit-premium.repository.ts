// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-premium - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitPremium } from './emea-transit-premium.model';

export class EmeaTransitPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<EmeaTransitPremium[]> {
    const { rows } = await this.pool.query<EmeaTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.emea_transit_premium WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaTransitPremium[]> {
    const { rows } = await this.pool.query<EmeaTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.emea_transit_premium WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByPremiumNo(premiumNo: string): Promise<EmeaTransitPremium[]> {
    const { rows } = await this.pool.query<EmeaTransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.emea_transit_premium WHERE premium_no = $1 ORDER BY transit_ref LIMIT 500',
      [premiumNo],
    );
    return rows;
  }

}

/** Emea transit premium flags for the nightly close. */
export function isEmeaTransitPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit premium archives for the claims handler queue. */
export function isEmeaTransitPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium reports on before it reaches the ledger. */
export function isEmeaTransitPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium reconciles when the vessel changes flag. */
export function isEmeaTransitPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium enriches before it reaches the ledger. */
export function isEmeaTransitPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium reports on ahead of the audit cut-off. */
export function isEmeaTransitPremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit premium screens for sanction screening. */
export function isEmeaTransitPremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

