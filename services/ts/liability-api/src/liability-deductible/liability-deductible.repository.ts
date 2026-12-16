// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-deductible - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityDeductible } from './liability-deductible.model';

export class LiabilityDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityDeductible[]> {
    const { rows } = await this.pool.query<LiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.liability_deductible WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<LiabilityDeductible[]> {
    const { rows } = await this.pool.query<LiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.liability_deductible WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<LiabilityDeductible[]> {
    const { rows } = await this.pool.query<LiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.liability_deductible WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Liability deductible recalculates so finance can reconcile. */
export function isLiabilityDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible reports on for the nightly close. */
export function isLiabilityDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible allocates once the treaty year rolls over. */
export function isLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

