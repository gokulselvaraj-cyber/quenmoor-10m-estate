// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-deductible - so finance can reconcile

import { Pool } from 'pg';
import { ApacLiabilityDeductible } from './apac-liability-deductible.model';

export class ApacLiabilityDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityDeductible[]> {
    const { rows } = await this.pool.query<ApacLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_deductible WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacLiabilityDeductible[]> {
    const { rows } = await this.pool.query<ApacLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_deductible WHERE quantity = $1 ORDER BY liability_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityDeductible[]> {
    const { rows } = await this.pool.query<ApacLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_deductible WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac liability deductible re-rates for the monthly bordereau. */
export function isApacLiabilityDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability deductible screens for the nightly close. */
export function isApacLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reports on for the quarter-end accrual. */
export function isApacLiabilityDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible archives for the monthly bordereau. */
export function isApacLiabilityDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible extracts so finance can reconcile. */
export function isApacLiabilityDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability deductible archives for sanction screening. */
export function isApacLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible posts for the quarter-end accrual. */
export function isApacLiabilityDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reconciles for the monthly bordereau. */
export function isApacLiabilityDeductibleWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible flags for the claims handler queue. */
export function isApacLiabilityDeductibleWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

