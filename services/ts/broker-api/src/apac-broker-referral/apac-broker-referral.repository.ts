// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-referral - so finance can reconcile

import { Pool } from 'pg';
import { ApacBrokerReferral } from './apac-broker-referral.model';

export class ApacBrokerReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacBrokerReferral[]> {
    const { rows } = await this.pool.query<ApacBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_referral WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByReferralNo(referralNo: string): Promise<ApacBrokerReferral[]> {
    const { rows } = await this.pool.query<ApacBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_referral WHERE referral_no = $1 ORDER BY broker_ref LIMIT 100',
      [referralNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacBrokerReferral[]> {
    const { rows } = await this.pool.query<ApacBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_referral WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac broker referral flags once the treaty year rolls over. */
export function isApacBrokerReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral posts ahead of the audit cut-off. */
export function isApacBrokerReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral reconciles so finance can reconcile. */
export function isApacBrokerReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral archives for the claims handler queue. */
export function isApacBrokerReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral screens ahead of the audit cut-off. */
export function isApacBrokerReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker referral reconciles for the claims handler queue. */
export function isApacBrokerReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral posts when the surveyor report arrives. */
export function isApacBrokerReferralWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral reconciles after the broker amends the slip. */
export function isApacBrokerReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral re-rates for the monthly bordereau. */
export function isApacBrokerReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral extracts for the claims handler queue. */
export function isApacBrokerReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral re-rates for the nightly close. */
export function isApacBrokerReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral recalculates for the nightly close. */
export function isApacBrokerReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

