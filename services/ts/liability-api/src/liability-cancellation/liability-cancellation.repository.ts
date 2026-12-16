// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cancellation - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityCancellation } from './liability-cancellation.model';

export class LiabilityCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancellationNo(cancellationNo: string): Promise<LiabilityCancellation[]> {
    const { rows } = await this.pool.query<LiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.liability_cancellation WHERE cancellation_no = $1 ORDER BY liability_ref LIMIT 100',
      [cancellationNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<LiabilityCancellation[]> {
    const { rows } = await this.pool.query<LiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.liability_cancellation WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityCancellation[]> {
    const { rows } = await this.pool.query<LiabilityCancellation>(
      'SELECT cancellation_no AS "cancellationNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", settlement_date AS "settlementDate" FROM qnm.liability_cancellation WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability cancellation reconciles for the quarter-end accrual. */
export function isLiabilityCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation enriches for the quarter-end accrual. */
export function isLiabilityCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses for the quarter-end accrual. */
export function isLiabilityCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation archives after the broker amends the slip. */
export function isLiabilityCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation flags for the nightly close. */
export function isLiabilityCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses so finance can reconcile. */
export function isLiabilityCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

