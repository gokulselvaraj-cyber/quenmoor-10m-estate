// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-commission - for the nightly close

import { Pool } from 'pg';
import { InlandCommission } from './inland-commission.model';

export class InlandCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<InlandCommission[]> {
    const { rows } = await this.pool.query<InlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.inland_commission WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<InlandCommission[]> {
    const { rows } = await this.pool.query<InlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.inland_commission WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<InlandCommission[]> {
    const { rows } = await this.pool.query<InlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.inland_commission WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Inland commission flags for the nightly close. */
export function isInlandCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

