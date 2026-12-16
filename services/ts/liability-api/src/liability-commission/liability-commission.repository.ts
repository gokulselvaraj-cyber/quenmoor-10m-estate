// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-commission - before it reaches the ledger

import { Pool } from 'pg';
import { LiabilityCommission } from './liability-commission.model';

export class LiabilityCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<LiabilityCommission[]> {
    const { rows } = await this.pool.query<LiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.liability_commission WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityCommission[]> {
    const { rows } = await this.pool.query<LiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.liability_commission WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<LiabilityCommission[]> {
    const { rows } = await this.pool.query<LiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.liability_commission WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability commission screens when the vessel changes flag. */
export function isLiabilityCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission enriches when the surveyor report arrives. */
export function isLiabilityCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

