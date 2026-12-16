// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-deductible - for the monthly bordereau

import { Pool } from 'pg';
import { TransitDeductible } from './transit-deductible.model';

export class TransitDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<TransitDeductible[]> {
    const { rows } = await this.pool.query<TransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", effective_date AS "effectiveDate" FROM qnm.transit_deductible WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<TransitDeductible[]> {
    const { rows } = await this.pool.query<TransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", effective_date AS "effectiveDate" FROM qnm.transit_deductible WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<TransitDeductible[]> {
    const { rows } = await this.pool.query<TransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", effective_date AS "effectiveDate" FROM qnm.transit_deductible WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Transit deductible extracts for the monthly bordereau. */
export function isTransitDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible validates for the quarter-end accrual. */
export function isTransitDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible reports on after the broker amends the slip. */
export function isTransitDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible posts when the surveyor report arrives. */
export function isTransitDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible posts for sanction screening. */
export function isTransitDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit deductible validates ahead of the audit cut-off. */
export function isTransitDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible approves for the monthly bordereau. */
export function isTransitDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible validates for the nightly close. */
export function isTransitDeductibleWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible archives for the nightly close. */
export function isTransitDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible extracts for the claims handler queue. */
export function isTransitDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible extracts so finance can reconcile. */
export function isTransitDeductibleWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

