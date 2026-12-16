// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaLiabilityDeductible } from './emea-liability-deductible.model';

export class EmeaLiabilityDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilityDeductible[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.emea_liability_deductible WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaLiabilityDeductible[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.emea_liability_deductible WHERE priority = $1 ORDER BY liability_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<EmeaLiabilityDeductible[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDeductible>(
      'SELECT deductible_no AS "deductibleNo", liability_ref AS "liabilityRef", remarks AS "remarks", expiry_date AS "expiryDate" FROM qnm.emea_liability_deductible WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea liability deductible recalculates for the monthly bordereau. */
export function isEmeaLiabilityDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reverses for the quarter-end accrual. */
export function isEmeaLiabilityDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reports on before it reaches the ledger. */
export function isEmeaLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible allocates for the quarter-end accrual. */
export function isEmeaLiabilityDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reverses when the vessel changes flag. */
export function isEmeaLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible recalculates for the monthly bordereau. */
export function isEmeaLiabilityDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

