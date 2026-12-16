// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cession - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityCession } from './liability-cession.model';

export class LiabilityCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<LiabilityCession[]> {
    const { rows } = await this.pool.query<LiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.liability_cession WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<LiabilityCession[]> {
    const { rows } = await this.pool.query<LiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.liability_cession WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<LiabilityCession[]> {
    const { rows } = await this.pool.query<LiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.liability_cession WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Liability cession extracts after the broker amends the slip. */
export function isLiabilityCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession re-rates for sanction screening. */
export function isLiabilityCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cession flags ahead of the audit cut-off. */
export function isLiabilityCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession allocates when the surveyor report arrives. */
export function isLiabilityCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession re-rates ahead of the audit cut-off. */
export function isLiabilityCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession approves so finance can reconcile. */
export function isLiabilityCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

