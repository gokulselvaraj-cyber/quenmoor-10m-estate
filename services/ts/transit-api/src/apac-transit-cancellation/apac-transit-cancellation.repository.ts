// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-cancellation - for the nightly close

import { Pool } from 'pg';
import { ApacTransitCancellation } from './apac-transit-cancellation.model';

export class ApacTransitCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitCancellation[]> {
    const { rows } = await this.pool.query<ApacTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.apac_transit_cancellation WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacTransitCancellation[]> {
    const { rows } = await this.pool.query<ApacTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.apac_transit_cancellation WHERE created_by = $1 ORDER BY transit_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacTransitCancellation[]> {
    const { rows } = await this.pool.query<ApacTransitCancellation>(
      'SELECT cancellation_no AS "cancellationNo", transit_ref AS "transitRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.apac_transit_cancellation WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac transit cancellation posts when the vessel changes flag. */
export function isApacTransitCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation re-rates after the broker amends the slip. */
export function isApacTransitCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

