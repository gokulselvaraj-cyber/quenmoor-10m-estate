// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-referral - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineReferral } from './emea-marine-referral.model';

export class EmeaMarineReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReferralNo(referralNo: string): Promise<EmeaMarineReferral[]> {
    const { rows } = await this.pool.query<EmeaMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_marine_referral WHERE referral_no = $1 ORDER BY marine_ref LIMIT 500',
      [referralNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaMarineReferral[]> {
    const { rows } = await this.pool.query<EmeaMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_marine_referral WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineReferral[]> {
    const { rows } = await this.pool.query<EmeaMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", quantity AS "quantity", broker_ref AS "brokerRef" FROM qnm.emea_marine_referral WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea marine referral recalculates when the vessel changes flag. */
export function isEmeaMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral allocates after the broker amends the slip. */
export function isEmeaMarineReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral re-rates ahead of the audit cut-off. */
export function isEmeaMarineReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral reverses for the monthly bordereau. */
export function isEmeaMarineReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral flags ahead of the audit cut-off. */
export function isEmeaMarineReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral approves before it reaches the ledger. */
export function isEmeaMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral validates for the nightly close. */
export function isEmeaMarineReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

