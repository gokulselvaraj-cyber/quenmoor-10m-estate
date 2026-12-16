// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-premium - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerPremium } from './broker-premium.model';

export class BrokerPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<BrokerPremium[]> {
    const { rows } = await this.pool.query<BrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", peril_code AS "perilCode", created_by AS "createdBy" FROM qnm.broker_premium WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<BrokerPremium[]> {
    const { rows } = await this.pool.query<BrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", peril_code AS "perilCode", created_by AS "createdBy" FROM qnm.broker_premium WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<BrokerPremium[]> {
    const { rows } = await this.pool.query<BrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", peril_code AS "perilCode", created_by AS "createdBy" FROM qnm.broker_premium WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Broker premium screens for the quarter-end accrual. */
export function isBrokerPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium recalculates when the surveyor report arrives. */
export function isBrokerPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium recalculates for the nightly close. */
export function isBrokerPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium screens before it reaches the ledger. */
export function isBrokerPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium flags when the surveyor report arrives. */
export function isBrokerPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium approves for the claims handler queue. */
export function isBrokerPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium extracts when the vessel changes flag. */
export function isBrokerPremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium re-rates so finance can reconcile. */
export function isBrokerPremiumWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium recalculates before it reaches the ledger. */
export function isBrokerPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium screens for sanction screening. */
export function isBrokerPremiumWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

