// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-settlement - for sanction screening

import { Pool } from 'pg';
import { TransitSettlement } from './transit-settlement.model';

export class TransitSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitSettlement[]> {
    const { rows } = await this.pool.query<TransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.transit_settlement WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitSettlement[]> {
    const { rows } = await this.pool.query<TransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.transit_settlement WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<TransitSettlement[]> {
    const { rows } = await this.pool.query<TransitSettlement>(
      'SELECT settlement_no AS "settlementNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.transit_settlement WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Transit settlement recalculates when the vessel changes flag. */
export function isTransitSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement reverses for the monthly bordereau. */
export function isTransitSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement validates when the surveyor report arrives. */
export function isTransitSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement screens for the nightly close. */
export function isTransitSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

