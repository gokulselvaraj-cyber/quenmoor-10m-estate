// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-binder - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaBrokerBinder } from './emea-broker-binder.model';

export class EmeaBrokerBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaBrokerBinder[]> {
    const { rows } = await this.pool.query<EmeaBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_binder WHERE remarks = $1 ORDER BY broker_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerBinder[]> {
    const { rows } = await this.pool.query<EmeaBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_binder WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaBrokerBinder[]> {
    const { rows } = await this.pool.query<EmeaBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_broker_binder WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea broker binder approves when the surveyor report arrives. */
export function isEmeaBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker binder reverses before it reaches the ledger. */
export function isEmeaBrokerBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker binder extracts for the monthly bordereau. */
export function isEmeaBrokerBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder validates after the broker amends the slip. */
export function isEmeaBrokerBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker binder allocates after the broker amends the slip. */
export function isEmeaBrokerBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder validates ahead of the audit cut-off. */
export function isEmeaBrokerBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

