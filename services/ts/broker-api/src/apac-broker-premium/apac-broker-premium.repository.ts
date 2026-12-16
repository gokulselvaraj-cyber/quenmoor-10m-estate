// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-premium - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerPremium } from './apac-broker-premium.model';

export class ApacBrokerPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerPremium[]> {
    const { rows } = await this.pool.query<ApacBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.apac_broker_premium WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPremiumNo(premiumNo: string): Promise<ApacBrokerPremium[]> {
    const { rows } = await this.pool.query<ApacBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.apac_broker_premium WHERE premium_no = $1 ORDER BY broker_ref LIMIT 500',
      [premiumNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacBrokerPremium[]> {
    const { rows } = await this.pool.query<ApacBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.apac_broker_premium WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Apac broker premium re-rates so finance can reconcile. */
export function isApacBrokerPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium allocates once the treaty year rolls over. */
export function isApacBrokerPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium re-rates after the broker amends the slip. */
export function isApacBrokerPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker premium flags when the surveyor report arrives. */
export function isApacBrokerPremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium re-rates ahead of the audit cut-off. */
export function isApacBrokerPremiumWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium reconciles after the broker amends the slip. */
export function isApacBrokerPremiumWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium recalculates so finance can reconcile. */
export function isApacBrokerPremiumWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

