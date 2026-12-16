// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-retrocession - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreRetrocession } from './emea-offshore-retrocession.model';

export class EmeaOffshoreRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.emea_offshore_retrocession WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.emea_offshore_retrocession WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaOffshoreRetrocession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", remarks AS "remarks" FROM qnm.emea_offshore_retrocession WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea offshore retrocession reverses for the monthly bordereau. */
export function isEmeaOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession enriches ahead of the audit cut-off. */
export function isEmeaOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

