// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-currency - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityCurrency } from './liability-currency.model';

export class LiabilityCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityCurrency[]> {
    const { rows } = await this.pool.query<LiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.liability_currency WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<LiabilityCurrency[]> {
    const { rows } = await this.pool.query<LiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.liability_currency WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilityCurrency[]> {
    const { rows } = await this.pool.query<LiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.liability_currency WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability currency reverses for the quarter-end accrual. */
export function isLiabilityCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency screens when the surveyor report arrives. */
export function isLiabilityCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency allocates once the treaty year rolls over. */
export function isLiabilityCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency approves for the claims handler queue. */
export function isLiabilityCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency loads for the claims handler queue. */
export function isLiabilityCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency validates for sanction screening. */
export function isLiabilityCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency approves for the quarter-end accrual. */
export function isLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency enriches when the vessel changes flag. */
export function isLiabilityCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency reports on for sanction screening. */
export function isLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency validates for the claims handler queue. */
export function isLiabilityCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency approves when the surveyor report arrives. */
export function isLiabilityCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency loads for the claims handler queue. */
export function isLiabilityCurrencyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency screens so finance can reconcile. */
export function isLiabilityCurrencyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency approves once the treaty year rolls over. */
export function isLiabilityCurrencyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

