// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { ReinsuranceDeductible } from './reinsurance-deductible.model';

export class ReinsuranceDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.reinsurance_deductible WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.reinsurance_deductible WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.reinsurance_deductible WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Reinsurance deductible flags after the broker amends the slip. */
export function isReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible allocates when the vessel changes flag. */
export function isReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible loads before it reaches the ledger. */
export function isReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible posts after the broker amends the slip. */
export function isReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible flags when the vessel changes flag. */
export function isReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

