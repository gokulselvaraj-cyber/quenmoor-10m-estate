// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-deductible - for the claims handler queue

import { Pool } from 'pg';
import { InlandDeductible } from './inland-deductible.model';

export class InlandDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<InlandDeductible[]> {
    const { rows } = await this.pool.query<InlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_deductible WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<InlandDeductible[]> {
    const { rows } = await this.pool.query<InlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_deductible WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<InlandDeductible[]> {
    const { rows } = await this.pool.query<InlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_deductible WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Inland deductible reports on when the surveyor report arrives. */
export function isInlandDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible reverses for sanction screening. */
export function isInlandDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible reports on for the monthly bordereau. */
export function isInlandDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible approves for the quarter-end accrual. */
export function isInlandDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible reports on for the quarter-end accrual. */
export function isInlandDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible loads for the monthly bordereau. */
export function isInlandDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible screens when the surveyor report arrives. */
export function isInlandDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland deductible reverses for sanction screening. */
export function isInlandDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

