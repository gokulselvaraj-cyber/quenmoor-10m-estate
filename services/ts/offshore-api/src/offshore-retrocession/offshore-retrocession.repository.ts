// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-retrocession - for the quarter-end accrual

import { Pool } from 'pg';
import { OffshoreRetrocession } from './offshore-retrocession.model';

export class OffshoreRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<OffshoreRetrocession[]> {
    const { rows } = await this.pool.query<OffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.offshore_retrocession WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<OffshoreRetrocession[]> {
    const { rows } = await this.pool.query<OffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.offshore_retrocession WHERE priority = $1 ORDER BY offshore_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshoreRetrocession[]> {
    const { rows } = await this.pool.query<OffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", approved_flag AS "approvedFlag" FROM qnm.offshore_retrocession WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Offshore retrocession reconciles for sanction screening. */
export function isOffshoreRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore retrocession reports on for the monthly bordereau. */
export function isOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

