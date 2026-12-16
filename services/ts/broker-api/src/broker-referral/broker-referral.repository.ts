// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-referral - after the broker amends the slip

import { Pool } from 'pg';
import { BrokerReferral } from './broker-referral.model';

export class BrokerReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<BrokerReferral[]> {
    const { rows } = await this.pool.query<BrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.broker_referral WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<BrokerReferral[]> {
    const { rows } = await this.pool.query<BrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.broker_referral WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<BrokerReferral[]> {
    const { rows } = await this.pool.query<BrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.broker_referral WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Broker referral archives for the quarter-end accrual. */
export function isBrokerReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral reverses for the nightly close. */
export function isBrokerReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral re-rates for the nightly close. */
export function isBrokerReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral archives when the vessel changes flag. */
export function isBrokerReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral validates so finance can reconcile. */
export function isBrokerReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral re-rates for the monthly bordereau. */
export function isBrokerReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral posts for the monthly bordereau. */
export function isBrokerReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral reverses for the quarter-end accrual. */
export function isBrokerReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral validates for the monthly bordereau. */
export function isBrokerReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral loads when the surveyor report arrives. */
export function isBrokerReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral reports on so finance can reconcile. */
export function isBrokerReferralWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

