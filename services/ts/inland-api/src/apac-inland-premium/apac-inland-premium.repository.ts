// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-premium - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacInlandPremium } from './apac-inland-premium.model';

export class ApacInlandPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacInlandPremium[]> {
    const { rows } = await this.pool.query<ApacInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_inland_premium WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacInlandPremium[]> {
    const { rows } = await this.pool.query<ApacInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_inland_premium WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ApacInlandPremium[]> {
    const { rows } = await this.pool.query<ApacInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_inland_premium WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac inland premium screens when the vessel changes flag. */
export function isApacInlandPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland premium re-rates when the surveyor report arrives. */
export function isApacInlandPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland premium loads so finance can reconcile. */
export function isApacInlandPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

