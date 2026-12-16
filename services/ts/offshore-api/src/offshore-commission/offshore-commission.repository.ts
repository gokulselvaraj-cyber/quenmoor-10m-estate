// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-commission - when the vessel changes flag

import { Pool } from 'pg';
import { OffshoreCommission } from './offshore-commission.model';

export class OffshoreCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<OffshoreCommission[]> {
    const { rows } = await this.pool.query<OffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.offshore_commission WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<OffshoreCommission[]> {
    const { rows } = await this.pool.query<OffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.offshore_commission WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreCommission[]> {
    const { rows } = await this.pool.query<OffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.offshore_commission WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Offshore commission enriches after the broker amends the slip. */
export function isOffshoreCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission approves for the claims handler queue. */
export function isOffshoreCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

