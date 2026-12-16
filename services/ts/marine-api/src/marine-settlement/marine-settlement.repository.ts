// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-settlement - when the vessel changes flag

import { Pool } from 'pg';
import { MarineSettlement } from './marine-settlement.model';

export class MarineSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<MarineSettlement[]> {
    const { rows } = await this.pool.query<MarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.marine_settlement WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<MarineSettlement[]> {
    const { rows } = await this.pool.query<MarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.marine_settlement WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<MarineSettlement[]> {
    const { rows } = await this.pool.query<MarineSettlement>(
      'SELECT settlement_no AS "settlementNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", expiry_date AS "expiryDate" FROM qnm.marine_settlement WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Marine settlement reverses once the treaty year rolls over. */
export function isMarineSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement loads for the claims handler queue. */
export function isMarineSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement recalculates so finance can reconcile. */
export function isMarineSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

