// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-referral - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacLiabilityReferral } from './apac-liability-referral.model';

export class ApacLiabilityReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityReferral[]> {
    const { rows } = await this.pool.query<ApacLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.apac_liability_referral WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ApacLiabilityReferral[]> {
    const { rows } = await this.pool.query<ApacLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.apac_liability_referral WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilityReferral[]> {
    const { rows } = await this.pool.query<ApacLiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.apac_liability_referral WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac liability referral validates for the claims handler queue. */
export function isApacLiabilityReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral allocates for the nightly close. */
export function isApacLiabilityReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral enriches when the vessel changes flag. */
export function isApacLiabilityReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral loads for the monthly bordereau. */
export function isApacLiabilityReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral posts for the monthly bordereau. */
export function isApacLiabilityReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral loads for the claims handler queue. */
export function isApacLiabilityReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral recalculates for the quarter-end accrual. */
export function isApacLiabilityReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

