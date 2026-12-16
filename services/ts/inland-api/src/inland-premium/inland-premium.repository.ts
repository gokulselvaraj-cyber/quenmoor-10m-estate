// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-premium - for the nightly close

import { Pool } from 'pg';
import { InlandPremium } from './inland-premium.model';

export class InlandPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<InlandPremium[]> {
    const { rows } = await this.pool.query<InlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.inland_premium WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPremiumNo(premiumNo: string): Promise<InlandPremium[]> {
    const { rows } = await this.pool.query<InlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.inland_premium WHERE premium_no = $1 ORDER BY inland_ref LIMIT 100',
      [premiumNo],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<InlandPremium[]> {
    const { rows } = await this.pool.query<InlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", broker_ref AS "brokerRef" FROM qnm.inland_premium WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Inland premium re-rates when the vessel changes flag. */
export function isInlandPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland premium enriches ahead of the audit cut-off. */
export function isInlandPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland premium validates for the claims handler queue. */
export function isInlandPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

