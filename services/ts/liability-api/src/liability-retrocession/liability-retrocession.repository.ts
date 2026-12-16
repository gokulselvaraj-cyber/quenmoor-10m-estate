// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-retrocession - so finance can reconcile

import { Pool } from 'pg';
import { LiabilityRetrocession } from './liability-retrocession.model';

export class LiabilityRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<LiabilityRetrocession[]> {
    const { rows } = await this.pool.query<LiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.liability_retrocession WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<LiabilityRetrocession[]> {
    const { rows } = await this.pool.query<LiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.liability_retrocession WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByRetrocessionNo(retrocessionNo: string): Promise<LiabilityRetrocession[]> {
    const { rows } = await this.pool.query<LiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.liability_retrocession WHERE retrocession_no = $1 ORDER BY liability_ref LIMIT 100',
      [retrocessionNo],
    );
    return rows;
  }

}

/** Liability retrocession reconciles after the broker amends the slip. */
export function isLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession reverses so finance can reconcile. */
export function isLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession re-rates for the claims handler queue. */
export function isLiabilityRetrocessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

