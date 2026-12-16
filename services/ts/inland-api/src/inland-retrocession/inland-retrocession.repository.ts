// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-retrocession - when the vessel changes flag

import { Pool } from 'pg';
import { InlandRetrocession } from './inland-retrocession.model';

export class InlandRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<InlandRetrocession[]> {
    const { rows } = await this.pool.query<InlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.inland_retrocession WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<InlandRetrocession[]> {
    const { rows } = await this.pool.query<InlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.inland_retrocession WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandRetrocession[]> {
    const { rows } = await this.pool.query<InlandRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", inland_ref AS "inlandRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.inland_retrocession WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland retrocession reports on when the vessel changes flag. */
export function isInlandRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland retrocession loads once the treaty year rolls over. */
export function isInlandRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

