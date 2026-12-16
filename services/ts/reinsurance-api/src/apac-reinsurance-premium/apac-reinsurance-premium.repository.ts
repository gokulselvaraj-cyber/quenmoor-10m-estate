// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-premium - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacReinsurancePremium } from './apac-reinsurance-premium.model';

export class ApacReinsurancePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacReinsurancePremium[]> {
    const { rows } = await this.pool.query<ApacReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.apac_reinsurance_premium WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacReinsurancePremium[]> {
    const { rows } = await this.pool.query<ApacReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.apac_reinsurance_premium WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacReinsurancePremium[]> {
    const { rows } = await this.pool.query<ApacReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.apac_reinsurance_premium WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac reinsurance premium archives after the broker amends the slip. */
export function isApacReinsurancePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium re-rates for sanction screening. */
export function isApacReinsurancePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium re-rates once the treaty year rolls over. */
export function isApacReinsurancePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium allocates when the surveyor report arrives. */
export function isApacReinsurancePremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium re-rates when the vessel changes flag. */
export function isApacReinsurancePremiumWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reverses for the quarter-end accrual. */
export function isApacReinsurancePremiumWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium screens when the vessel changes flag. */
export function isApacReinsurancePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

