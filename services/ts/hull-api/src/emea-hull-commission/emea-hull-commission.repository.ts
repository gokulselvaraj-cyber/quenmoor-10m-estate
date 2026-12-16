// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-commission - for the claims handler queue

import { Pool } from 'pg';
import { EmeaHullCommission } from './emea-hull-commission.model';

export class EmeaHullCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaHullCommission[]> {
    const { rows } = await this.pool.query<EmeaHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.emea_hull_commission WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaHullCommission[]> {
    const { rows } = await this.pool.query<EmeaHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.emea_hull_commission WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullCommission[]> {
    const { rows } = await this.pool.query<EmeaHullCommission>(
      'SELECT commission_no AS "commissionNo", hull_ref AS "hullRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.emea_hull_commission WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Emea hull commission screens for sanction screening. */
export function isEmeaHullCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull commission screens for the nightly close. */
export function isEmeaHullCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

